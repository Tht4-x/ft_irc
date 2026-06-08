/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Kick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrakipaj <mrakipaj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 16:04:23 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/29 15:44:10 by mrakipaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"

void Commands::kick(Client* client, Server* server, std::vector<std::string>& args)
{
   	if (args.size() < 2)
	{
		server->sendToClient(client->getFd(), ":server 461 * KICK : Not enough parameters\r\n");
		return;
	}
    Channel* channel = server->getChannel(args[0]);
    if (!channel)
    {
        server->sendToClient(client->getFd(), ":server 403 * " + args[0] + " : No such channel\r\n");
        return;
    }
    if (!channel->isOperator(client->getFd()))
    {
        server->sendToClient(client->getFd(), ":server 482 : You're not an operator of this channel\r\n");
        return ;
    }
    int targetFd;
    Client *target = findTarget(args[1], server);
	if (target)
        targetFd = target->getFd();
    else
    {
        server->sendToClient(client->getFd(), ":server 401 : " + args[1] + " not found\r\n");
        return ; 
    }
    if (!channel->isMember(targetFd))
    {
        server->sendToClient(client->getFd(), ":server 441 : " + args[1] + " is not in this channel\r\n");
        return ; 
    }
    channel->removeMember(targetFd);
	target->removeChannel(channel->getName());
    server->sendToClient(client->getFd(), args[1] + " has been succesfully kicked !\r\n");
    server->sendToClient(targetFd, "You have been kicked from channel " + channel->getName() + " !\r\n");
    if (args.size() > 2)
    {
        std::string reason = args[2];
        for (size_t i = 3; i < args.size(); i++)
            reason = reason + " " + args[i];
        server->sendToClient(targetFd, "Reason : " + reason + "\r\n");
    }
    channel->broadcast(":" + target->getNickname() + "!" + target->getUsername() + "@host has been kicked from " + channel->getName() + " !\r\n", -1);
}