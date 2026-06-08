/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Privmsg.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 15:59:10 by asdiallo          #+#    #+#             */
/*   Updated: 2026/06/06 16:15:13 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"
#include <fstream>

static bool containsBadWord(const std::string& msg)
{
    std::ifstream file("badwords.txt");
    if (!file.is_open())
        return false;

    std::string lower = msg;
    for (size_t i = 0; i < lower.size(); i++)
        lower[i] = tolower(lower[i]);

    std::string word;
    while (std::getline(file, word))
    {
        if (!word.empty() && lower.find(word) != std::string::npos)
            return true;
    }
    return false;
}


static void handleBadWord(Client* client, Server* server, std::string target)
{
	static std::map<std::string, int> warnings;
	std::string nick = client->getNickname();
	warnings[nick]++;
	if (warnings[nick] == 1)
	{
		server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " :" + PINK + "Watch your language ! Warning 1/2." + RESET + "\r\n");
	}
	else if (warnings[nick] == 2)
	{
		server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " :" + PINK + "Final warning ! Next offense = kick from server. Warning 2/2." + RESET + "\r\n");
	}
	else
	{
		const std::vector<std::string>& channels = client->getJoinedChannels();
		for (size_t i = 0; i < channels.size(); i++)
		{
			Channel* chan = server->getChannel(channels[i]);
			if (chan)
			{
				chan->removeMember(client->getFd());
				chan->broadcast(":" + client->getNickname() + "!" + client->getUsername() + "@host has been kicked from " + chan->getName() + " !\r\n", -1);
			}
			client->removeChannel(channels[i]);
		}
		warnings.erase(nick);
		server->sendToClient(client->getFd(), ":RobotIRC!bot@server KICK " + target + " :" + PINK + "I warned you, bye !" + RESET + "\r\n");
		server->disconnectClient(client->getFd());
	}
}

void Commands::privmsg(Client* client, Server* server, std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		server->sendToClient(client->getFd(), ":server 461 * PRIVMSG : Not enough parameters\r\n");
		return;
	}
	const std::string& target = args[0];
	std::string message = args[1];
	for (size_t i = 2; i < args.size(); i++)
		message = message + " " + args[i];
	if (containsBadWord(message))
	{
		handleBadWord(client, server, args[0]);
		return;
	}
	if (target[0] == '#')
	{
		Channel* channel = server->getChannel(target);
		if (!channel)
		{
			server->sendToClient(client->getFd(), ":server 403 * " + target + " : No such channel\r\n");
			return;
		}
		if (!channel->isMember(client->getFd()))
		{
			server->sendToClient(client->getFd(), ":server 442 * " + target + " : You're not on that channel\r\n");
			return;
		}
		std::string msg = ":" + client->getNickname() + "!" + client->getUsername() + "@host PRIVMSG " + target + " :" + message + "\r\n";
		channel->broadcast(msg, client->getFd()); //on exclu l'expediteur
	}
	else
	{
		const std::map<int, Client*>& clients = server->getClients();
		Client* dest = NULL;
		for (std::map<int, Client*>::const_iterator it = clients.begin(); it != clients.end(); ++it)
		{
			if (it->second->getNickname() == target)
			{
				dest = it->second;
				break;
			}
		}
		if (!dest)
		{
			server->sendToClient(client->getFd(), " :server 401 * " + target + " : No such nick\r\n");
			return;
		}
		std::string msg = ":" + client->getNickname() + "!" + client->getUsername() + "@host PRIVMSG " + target + " :" + message + "\r\n";
		server->sendToClient(dest->getFd(), msg);
	}
}