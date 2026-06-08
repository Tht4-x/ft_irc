/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Nick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asdiallo <asiya040906@gmail.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/23 10:12:46 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/25 16:17:16 by asdiallo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"
#include <cctype>

static bool isValidNick(const std::string& nick)
{
	if (nick.empty() || nick.size() > 9)
		return false;
	for (size_t i = 0; i < nick.size(); i++)
	{	
		char c = nick[i];
		if (!std::isalnum(c) && c != '_' && c != '-' &&
			c != '[' && c != ']' && c != '\\' && c != '^' &&
			c != '{' && c != '}' && c != '|')
			return false;
	}
	return true;
}

void Commands::nick(Client* client, Server* server, std::vector<std::string>& args)
{
	if (!client->isAuthentificated())
	{
		server->sendToClient(client->getFd(), "server: 451 * :You have not registered\r\n");
		return ;
	}
	if (args.empty())
	{
		server->sendToClient(client->getFd(), ":server 431 * :No nickname given\r\n");
		return ;
	}
	const std::string& newNick = args[0];
	if (!isValidNick(newNick))
	{
		server->sendToClient(client->getFd(), ":server 432 * " + newNick + " :Erroneous nickname\r\n");
		return ;
	}

	const std::map<int, Client*>& clients = server->getClients();
	for (std::map<int, Client*>::const_iterator it = clients.begin(); it != clients.end(); ++it)
	{
		if (it->second != client && it->second->getNickname() == newNick)
		{
			server->sendToClient(client->getFd(), ":server 433 * " + newNick + " :Nickname os already in use\r\n");
			return;
		}
	}

	if (client->isRegistered())
	{
		std::string msg = ":" + client->getNickname() + "!" + client->getUsername() + "@host NICK " + newNick + "\r\n";
		const std::vector<std::string>& channels = client->getJoinedChannels();
		for (size_t i = 0; i < channels.size(); i++)
		{
			Channel* chan = server->getChannel(channels[i]);
			if (chan)
				chan->broadcast(msg, -1);
		}
	}
	client->setNickname(newNick);
	Commands::tryRegister(client, server);
}