/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Join.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asdiallo <asiya040906@gmail.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 15:59:44 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/26 15:32:36 by asdiallo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"

void Commands::join(Client* client, Server* server, std::vector<std::string>& args)
{
    if (args.empty())
    {
        server->sendToClient(client->getFd(), ":server 461 * JOIN :Not enough parameters\r\n");
        return;
    }
    const std::string& channelName = args[0];
    if (channelName[0] != '#')
    {
        server->sendToClient(client->getFd(), ":server 476 * " + channelName + " :Bad channel name\r\n");
        return;
    }
    //recuperer le mot de passe
    std::string key = "";
    if (args.size() >= 2)
        key = args[1];
    //cree le channel si il n'existe pas encore
    Channel* channel = server->getChannel(channelName);
    if (!channel)
    {
        server->addChannel(channelName);
        channel = server->getChannel(channelName);
        channel->addMember(client);
        channel->addOperator(client->getFd());
        client->addChannel(channelName);
    }
    //sinon verifier si le client peut rejoindre
    else
    {
        if (!channel->canJoin(client, key))
        {
            if (channel->isInvitedOnly() && !channel->isInvited(client->getFd()))
                server->sendToClient(client->getFd(), ":server 473 * " + channelName + " :Cannot join channel (+i)\r\n"); //invite only
            else if (channel->getUserLimit() > 0 && channel->getMembersCount() >= channel->getUserLimit())
                server->sendToClient(client->getFd(), ":server 471 * " + channelName + " :Cannot join channel (+l)\r\n"); //limite
            else if (!channel->getKey().empty() && channel->getKey() != key)
                server->sendToClient(client->getFd(), ":server 475 * " + channelName + " :Cannot join channel (+k)\r\n"); //no key
            return;
        }
        channel->addMember(client);
        client->addChannel(channelName);
    }
    std::string joinMsg = ":" + client->getNickname() + "!" + client->getUsername() + "@host JOIN " + channelName + "\r\n";
    channel->broadcast(joinMsg, -1); // -1 envoyer a tt le monde

    //envoyer la liste des membres au nouveau
    std::string nameList = "";
    const std::map<int, Client*>& members = channel->getMembers();
    for (std::map<int, Client*>::const_iterator it = members.begin(); it != members.end(); ++it)
    {
        if (channel->isOperator(it->first))
            nameList += "@";
        nameList += it->second->getNickname() + " ";
    }
    server->sendToClient(client->getFd(), ":server 353 " + client->getNickname() + " = " + channelName + " :" + nameList + "\r\n");
    server->sendToClient(client->getFd(), ":server 366 " + client->getNickname() + " " + channelName + " :End of /NAMES list\r\n");
}
