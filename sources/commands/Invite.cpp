/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Invite.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 16:04:01 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/28 14:38:17 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"

void Commands::invite(Client* client, Server* server, std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        server->sendToClient(client->getFd(), ":server 461 * INVITE :Not enough parameters\r\n");
        return ;
    }
    const std::string& targetNick = args[0];
    const std::string& channelName = args[1];
    Channel* channel = server->getChannel(channelName);
    if (!channel)
    {
        server->sendToClient(client->getFd(), ":server 403 * " + channelName + " :No such channel\r\n");
        return;
    }
    if (!channel->isMember(client->getFd()))
    {
        server->sendToClient(client->getFd(), ":server 442 * " + channelName + " :You're not on that channel\r\n");
        return;
    }
    if (!channel->isOperator(client->getFd()))
    {
        server->sendToClient(client->getFd(), ":server 482 * " + channelName + " :You're not channel operator\r\n");
        return;
    }
    Client* target = NULL;
    const std::map<int, Client*>& clients = server->getClients();
    for (std::map<int, Client*>::const_iterator it = clients.begin(); it != clients.end(); ++it)
    {
        if (it->second->getNickname() == targetNick)
        {
            target = it->second;
            break;
        }
    }
    if (!target)
    {
        server->sendToClient(client->getFd(), ":server 401 * " + targetNick + " :No such nick\r\n");
        return;
    }
    if (channel->isMember(target->getFd()))
    {
        server->sendToClient(client->getFd(), ":server 443 * " + targetNick + " " + channelName + " :is already on channel\r\n");
        return;
    }
    channel->addInvite(target->getFd());
    server->sendToClient(client->getFd(), " :server 341 " + client->getNickname() + " " + targetNick + " " + channelName + "\r\n");
    server->sendToClient(target->getFd(), ":" + client->getNickname() + "!" + client->getUsername() + "@host INVITE " + targetNick + " " + channelName + "\r\n");
}