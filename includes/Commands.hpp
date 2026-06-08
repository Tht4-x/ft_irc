/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Commands.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrakipaj <mrakipaj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 08:16:25 by asdiallo          #+#    #+#             */
/*   Updated: 2026/06/02 17:37:01 by mrakipaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Server.hpp"

class Commands
{
	public :
			static void execute(const std::string& raw, Client* client, Server* server);
			static void tryRegister(Client* client, Server* server);
	
	private:
		//parser
		static std::string	extractCommand(const std::string& raw);
		static std::vector<std::string> extractArgs(const std::string& raw);
		
		
		// fonction par commande
		static void nick(Client* client, Server* server, std::vector<std::string>& args);
		static void user(Client* client, Server* server, std::vector<std::string>& args);
		static void pass(Client* client, Server* server, std::vector<std::string>& args);
		static void join(Client* client, Server* server, std::vector<std::string>& args);
		static void privmsg(Client* client, Server* server, std::vector<std::string>& args);
		static void kick(Client* client, Server* server, std::vector<std::string>& args);
		static void invite(Client* client, Server* server, std::vector<std::string>& args);
		static void topic(Client* client, Server* server, std::vector<std::string>& args);
		static void mode(Client* client, Server* server, std::vector<std::string>& args);
		static void quit(Client* client, Server* server, std::vector<std::string>& args);
		static void part(Client* client, Server* server, std::vector<std::string>& args);
		
		static void botHelp(Client* client, Server* server, std::string target);
		static void botTime(Client* client, Server* server, std::string target);
		static void botUptime(Client* client, Server* server, std::string target);
		static void botRoll(Client* client, Server* server, std::string target);
		static void botEightBall(Client* client, Server* server, std::vector<std::string>& args);
		static void botWeather(Client* client, Server* server, std::vector<std::string>& args, std::string city);
		static void cap(Client* client, Server* server, std::vector<std::string>& args);
		static void ping(Client* client, Server* server, std::vector<std::string>& args);
		static void pong(Client* client, Server* server);
		static bool is_bot_command(Client* client, Server* server, std::vector<std::string>& args);
		
		static Client*	findTarget(std::string target, Server *server);
};
