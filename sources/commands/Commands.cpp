/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 08:31:55 by asdiallo          #+#    #+#             */
/*   Updated: 2026/06/06 14:22:03 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Commands.hpp"
#include <sstream>

std::string Commands::extractCommand(const std::string& raw)
{
	size_t pos = raw.find(' ');
	std::string command;
	
	if (pos == std::string::npos)
		command = raw;
	else
		command = raw.substr(0, pos);
	
	//retirer le \r\r si il est present
	if (!command.empty() && command[command.size() - 1] == '\r')
		command.erase(command.size() -1);
	return command;
}

std::vector<std::string> Commands::extractArgs(const std::string& raw)
{
	std::vector<std::string> args;
	size_t pos = raw.find(' ');
	
	if (pos == std::string::npos)
		return args;
	std::string rest = raw.substr(pos + 1);
	std::istringstream iss(rest);
	std::string token;
	
	while (iss >> token)
	{
		if (token[0] == ':')
		{
			std::string trailing = token.substr(1);
			std::string extra;
			while (std::getline(iss, extra))
				trailing += extra;
			args.push_back(trailing);
			break;
		}
		args.push_back(token);
	}
	return args;
}

void Commands::ping(Client* client, Server* server, std::vector<std::string>& args)
{
	std::string token = args.empty() ? "server" : args[0];
	server->sendToClient(client->getFd(), ":server PONG server :" + token + "\r\n");
}

void Commands::pong(Client* client, Server* server)
{
	(void)client;
	(void)server;
}



bool Commands::is_bot_command(Client* client, Server* server, std::vector<std::string>& args){

	if (args.size() < 2)
		return false;
		
	std::istringstream iss(args[1]);
	std::string cmd;
	std::string bot_arg = "";
	iss >> cmd; //exctract the first word of the command I write
	iss >> bot_arg; //extracts the second word-for the city weather
		
	std::cout << args.size() << "The command is  " << cmd << std::endl;
	if (cmd == "!help" && bot_arg == "")
	{
		botHelp(client, server, args[0]);
		return true;
	}
	if (cmd == "!roll" && bot_arg == "")
	{
		botRoll(client, server, args[0]);
		return true;
	}
	if (cmd == "!time" && bot_arg == "")
	{
		botTime(client, server, args[0]);
		return true;
	}
	if (cmd == "!uptime" && bot_arg == "")
	{
		botUptime(client, server, args[0]);
		return true;
	}
	if (cmd == "!8ball")
	{
		privmsg(client, server, args);
		botEightBall(client, server, args);
		return true;
	}
	if (cmd == "!weather")
	{
		botWeather(client, server, args, bot_arg);
		return true;
	}
	return false;

	
}



void Commands::execute(const std::string& raw, Client* client, Server* server)
{
	std::string command = extractCommand(raw);
	std::vector<std::string> args = extractArgs(raw);	
	if (command != "PASS" && command != "CAP" && command != "NICK" && command != "USER" && !client->isAuthentificated())
	{
		server->sendToClient(client->getFd(), ":server 451 * :You have not registered\r\n");
		return;
	}
	if (command != "PASS" && command != "CAP" && command != "NICK" && command != "USER" && !client->isRegistered())
	{
		server->sendToClient(client->getFd(), ":server 451 * :You have not registered\r\n");
		return ;
	}
	if (command == "NICK")
		nick(client, server, args);
	else if (command == "USER")
		user(client, server, args);
	else if (command == "PASS")
		pass(client, server, args);
	else if (command == "JOIN")
		join(client, server, args);
	else if (command == "PRIVMSG"){
		if(!is_bot_command(client, server, args))
			privmsg(client, server, args);
	}
	else if (command == "PART")
		part(client, server, args);
	else if (command == "KICK")
		kick(client, server, args);
	else if (command == "INVITE")
		invite(client, server, args);
	else if (command == "TOPIC")
		topic(client, server, args);
	else if (command == "MODE")
		mode(client, server, args);
	else if (command == "QUIT")
		quit(client, server, args);
	else if (command == "CAP")
		cap(client, server, args);
	else if (command == "PING") //added this with my last commit
		ping(client, server, args);
	else if (command == "PONG")
		pong(client, server);
}

void Commands::tryRegister(Client* client, Server* server)
{
	if (client->isRegistered())
		return;
	if (!client->isAuthentificated())
		return ;
	if (client->getNickname().empty())
		return ;
	if (client->getUsername().empty())
		return;
	
	client->setRegistered(true);

	const std::string& nick = client->getNickname();
	const std::string& user = client->getUsername();

	server->sendToClient(client->getFd(), ":server 001 " + nick + " :Welcome to the IRC Network " + nick + "!" + user + "@host\r\n");
	server->sendToClient(client->getFd(), ":server 002 " + nick + " :Your host is ircserv, running version 1.0\r\n");
	server->sendToClient(client->getFd(), ":server 003 " + nick + " :This server was created today\r\n");
	server->sendToClient(client->getFd(), ":server 004 " + nick + " ircserv 1.0 o iklt\r\n");
}

Client*		Commands::findTarget(std::string target, Server *server)
{
	Client	*client = NULL;
	const std::map<int, Client*>& clients = server->getClients();
	for (std::map<int, Client*>::const_iterator it = clients.begin(); it != clients.end(); ++it)
	{
		if (it->second->getNickname() == target)
		{
			client = it->second;
			break;
		}
	}
	return (client);
}

void Commands::cap(Client* client, Server* server, std::vector<std::string>& args)
{
	if (args.empty())
		return;
	if (args[0] == "LS")
		server->sendToClient(client->getFd(), ":server CAP * LS :\r\n");
	else if (args[0] == "END")
		return;
	(void)client;
	(void)server;
}