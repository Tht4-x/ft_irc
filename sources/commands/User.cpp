/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   User.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asdiallo <asiya040906@gmail.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 15:58:59 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/25 17:00:24 by asdiallo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"
#include "Client.hpp"

void Commands::user(Client* client, Server* server, std::vector<std::string>& args)
{
	if (client->isRegistered())
	{
		server->sendToClient(client->getFd(), ":server 462 " + client->getNickname() + " :You may not reregistered\r\n");
		return;
	}
	if (args.size() < 4)
	{
		server->sendToClient(client->getFd(), ":server 461 * USER :Not enough paramters\r\n");
		return;
	}
	client->setUsername(args[0]);
	client->setRealname(args[3]);
	Commands::tryRegister(client, server);
}