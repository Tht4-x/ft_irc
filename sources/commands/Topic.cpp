/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Topic.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 16:04:37 by asdiallo          #+#    #+#             */
/*   Updated: 2026/06/06 16:30:19 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"

void Commands::topic(Client* client, Server* server, std::vector<std::string>& args)
{
    if (args.empty())
    {
        server->sendToClient(client->getFd(), ":server 461 " + client->getNickname() + " TOPIC :Not enough parameters\r\n");
        return ;
    }
    std::string channelName = args[0];
    Channel* channel = server->getChannel(channelName);
    if (!channel)
    {
        server->sendToClient(client->getFd(), ":server 403 " + client->getNickname() + " " + channelName + " :No such channel\r\n");
        return ;
    }
    if (!channel->isMember(client->getFd()))
    {
        server->sendToClient(client->getFd(), ":server 442 " + client->getNickname() + " " + channelName + " :You're not on that channel\r\n");
        return ;
    }
    //si args n'a qu'un seul element le client veut juste lire le topic pour le changer
    if (args.size() == 1)
    {
        std::string topic = channel->getTopic();
        if (topic.empty())
            server->sendToClient(client->getFd(), ":server 331 " + client->getNickname() + " " + channelName + " :No topic is set\r\n");
        else
            server->sendToClient(client->getFd(), ":server 332 " + client->getNickname() + " " + channelName + " :" + topic + "\r\n");
        return;
    }
    //modification topic 
    if (channel->isTopicRestricted() && !channel->isOperator(client->getFd()))
    {
        server->sendToClient(client->getFd(), ":server 331 " + client->getNickname() + " " + channelName + " :You're not channel operator\r\n");
        return ;
    }
    //construction du nouveau topic
    std::string newTopic = args[1];
    if (!newTopic.empty() && newTopic[0] == ':')
        newTopic = newTopic.substr(1);
    for (size_t i = 2; i < args.size(); i++)
        newTopic += " " + args[i];
    channel->setTopic(newTopic);
    std::string msg = ":" + client->getNickname() + "!" + client->getUsername() + "@localhost TOPIC " + channelName + " :" + newTopic + "\r\n"; 
    channel->broadcast(msg);
}