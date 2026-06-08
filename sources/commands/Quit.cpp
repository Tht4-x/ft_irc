/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Quit.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xasiy <xasiy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 16:04:30 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/28 12:27:39 by xasiy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"

void Commands::quit(Client* client, Server* server, std::vector<std::string>& args)
{
    std::string reason = "Client disconnected";
    if (!args.empty())
        reason = args[0];
    std::string quitMsg = ":" + client->getNickname() + "!" + client->getUsername() + "@localhost QUIT :" + reason + "\r\n";
    //parcours tout les channels du client
    std::vector<std::string> joinChannels = client->getJoinedChannels();
    for (size_t i = 0; i < joinChannels.size(); i++)
    {
        Channel* channel = server->getChannel(joinChannels[i]);
        if (channel)
        {
            channel->broadcast(quitMsg, client->getFd());
            channel->removeMember(client->getFd());   
        }
    }
    server->disconnectClient(client->getFd());
}