/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Pass.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asdiallo <asiya040906@gmail.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/23 09:55:33 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/23 10:11:40 by asdiallo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"

void Commands::pass(Client* client, Server* server, std::vector<std::string>& args)
{
	if (client->isRegistered())
	{
		server->sendToClient(client->getFd(), ":server 461 " + client->getNickname() + " :you may not register\r\n");
		return;
	}
	if (args.empty())
	{
		server->sendToClient(client->getFd(), ":server 461 * PASS :Not enough parameters\r\n");
		return ;
	}
	if (args[0] != server->getpassword())
	{
		server->sendToClient(client->getFd(), ":server 464 * :Password incorrect\r\n");
		return ;
	}
	client->setAutenticated(true);
}