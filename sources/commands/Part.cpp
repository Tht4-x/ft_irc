/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Part.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asdiallo <asiya040906@gmailc.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 16:24:19 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/28 10:21:27 by asdiallo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"

void Commands::part(Client* client, Server* server, std::vector<std::string>& args)
{
	if (args.empty())
	{
		server->sendToClient(client->getFd(), ":server 461 * PART :Not enough parameters\r\n");
		return;
	}
	const std::string& channelName = args[0];
	
	//verification si channel existe ou pas
	Channel* channel = server->getChannel(channelName);
	if (!channel)
	{
		server->sendToClient(client->getFd(), ":server 403 * " + channelName + " :No such channel\r\n");
		return;
	}
	//est ce que le client est bien dans la channel ? 
	if (!channel->isMember(client->getFd()))
	{
		server->sendToClient(client->getFd(), ":server 442 * " + channelName + " :You're not on that channel\r\n");
		return;
	}
	
	std::string reason = "";
	if (args.size() >= 2)
		reason = args[1];

	//envoyer une notif a tout le monde avant de retirer le client
	std::string msg = ":" + client->getNickname() + "!" + client->getUsername() + "@host PART " + channelName;
	if (!reason.empty())
		msg += " :" + reason;
	msg += "\r\n";
	channel->broadcast(msg, -1);

	channel->removeMember(client->getFd());
	client->removeChannel(channelName);
	channel->removeInvite(client->getFd());
	//supprimer le channel si il est vide
	if (channel->getMembersCount() == 0)
		server->removeChannel(channelName);
}