/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mode.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xasiy <xasiy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 15:59:32 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/28 12:04:46 by xasiy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"

bool    isNumber(std::string s)
{
    for (int i = 0; s[i]; i++)
    {
        if (!isdigit(s[i]))
            return false;
    }
    return true;    
}

void Commands::mode(Client* client, Server* server, std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        server->sendToClient(client->getFd(), ":server 461 : Not enough parameters\r\n");
        return;
    }
    Channel* channel = server->getChannel(args[0]);
    if (!channel)
    {
        server->sendToClient(client->getFd(), ":server 403 * " + args[0] + " : No such channel\r\n");
        return;
    }
    if (!channel->isMember(client->getFd()))
    {
        server->sendToClient(client->getFd(), ":server 442 : You're not a member of this channel\r\n");
        return ;
    }
    if (!channel->isOperator(client->getFd()))
    {
        server->sendToClient(client->getFd(), ":server 482 : You're not an operator of this channel\r\n");
        return ;
    }
    
    size_t  indexUsed = 0;
    for (size_t index = 1; index < args.size(); index = index + 1 + indexUsed)
    {
		bool    action = true;
        indexUsed = 0;
        for (size_t i = 0; args[index][i]; i++)
        {
            if (args[index][i] == '+')
            {
                action = true ;
                continue ;
            }
            if (args[index][i] == '-')
            {
                action = false ;
                continue ;
            }
            if (args[index][i] == 'i')
			{
                channel->setInviteOnly(action);
				server->sendToClient(client->getFd(), ": InviteOnly mode has been set to " + std::string(action ? "ON" : "OFF") + "\r\n");
                continue ;
			}
            if (args[index][i] == 't')
			{
                channel->setTopicRestricted(action);
				server->sendToClient(client->getFd(), ": TopicRestricted mode has been set to " + std::string(action ? "ON" : "OFF") + "\r\n");
                continue ;
			}
            if (args[index][i] == 'k')
            {
                if (action == false)
				{
                    channel->clearKey();
					server->sendToClient(client->getFd(), ": There is no longer password for this channel\r\n");
				}
                if (action == true && args.size() > index + 1 + indexUsed)
                {
                    channel->setKey(args[index + 1 + indexUsed]);
					server->sendToClient(client->getFd(), ": Password changed\r\n");
                    indexUsed++;
                }
                continue ;
            }
            if (args[index][i] == 'l')
            {
                if (action == false)
				{
                    channel->clearUserLimit();
					server->sendToClient(client->getFd(), ": There is no longer user limit for this channel\r\n");
				}
                else if (action == true && args.size() > index + 1 + indexUsed)
                {
                    if (isNumber(args[index + 1 + indexUsed]))
					{
                        channel->setUserLimit(atoi(args[index + 1 + indexUsed].c_str()));
						server->sendToClient(client->getFd(), ": User limit has been changed for this channel\r\n");
					}
                    else
                    	server->sendToClient(client->getFd(), ": User limit must be a number\r\n");
                    indexUsed++;
                }
				else
					server->sendToClient(client->getFd(), ": User limit is not declared\r\n");
                continue ;
            }          
            if (args[index][i] == 'o')
            {
				if (args.size() <= index + 1 + indexUsed)
				{
					server->sendToClient(client->getFd(), ": Operator is not declared\r\n");
				}
                else
				{
                    int tempFd;
                    Client *target = findTarget(args[index + 1 + indexUsed], server);
					if (target)
                        tempFd = target->getFd();
                    else
                    {
                        server->sendToClient(client->getFd(), ":server 442 : " + args[index + 1 + indexUsed] + " not found\r\n");
                        continue ;
                    }
					if (action == true && !channel->isMember(tempFd))
					{
						server->sendToClient(client->getFd(), ": " + args[index + 1 + indexUsed] + " must be member of this channel\r\n");
						indexUsed++;
						continue ;
					}
					if (action == false && !channel->isOperator(tempFd))
						server->sendToClient(client->getFd(), ": " + args[index + 1 + indexUsed] + " is not operator of this channel\r\n");
					else if (action == false && channel->isOperator(tempFd))
					{
						channel->removeOperator(tempFd);
						server->sendToClient(client->getFd(), ": " + args[index + 1 + indexUsed] + " is no longer operator of this channel\r\n");
					}
					else if (action == true && channel->isOperator(tempFd))
						server->sendToClient(client->getFd(), ": " + args[index + 1 + indexUsed] + " is already operator of this channel\r\n");
					else if (action == true && !channel->isOperator(tempFd))
					{
						channel->addOperator(tempFd);
						server->sendToClient(client->getFd(), ": " + args[index + 1 + indexUsed] + " become operator of this channel\r\n");
					}
					indexUsed++;
				}
                continue ;
	        }
	    }
	}
}