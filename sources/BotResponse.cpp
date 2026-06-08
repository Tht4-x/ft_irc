/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BotResponse.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrakipaj <mrakipaj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/29 18:19:40 by mrakipaj          #+#    #+#             */
/*   Updated: 2026/06/02 18:31:57 by mrakipaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Commands.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include <sstream>
#include <ctime>
#include <netdb.h>
#include <sys/time.h>

static time_t g_startTime = time(NULL);

void Commands::botHelp(Client* client, Server* server, std::string target)
{
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " : " + PINK + "=== Available Commands ===" + RESET + "\r\n");
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " : " + PINK + "!help               " + RESET + "- Show this menu\r\n");
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " : " + PINK + "!time               " + RESET + "- Current server time\r\n");
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " : " + PINK + "!uptime             " + RESET + "- Server uptime\r\n");
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " : " + PINK + "!roll               " + RESET + "- Roll d6\r\n");
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " : " + PINK + "!8ball <question>   " + RESET + "- Magic 8ball\r\n");
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " : " + PINK + "!weather <city>     " + RESET + "- Get weather\r\n");
}

void Commands::botTime(Client* client, Server* server, std::string target)
{
	time_t now = time(NULL);
	char buf[64];
	strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " : " + PINK + "Current time: " + PINK + std::string(buf) + RESET + "\r\n");
}

void Commands::botUptime(Client* client, Server* server, std::string target)
{
	long seconds = (long)(time(NULL) - g_startTime);
	long hours   = seconds / 3600;
	long minutes = (seconds % 3600) / 60;
	long secs    = seconds % 60;
	std::ostringstream oss;
	oss << hours << "h " << minutes << "m " << secs << "s";
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + target + " : " PINK + "Uptime: "  + oss.str() + RESET + "\r\n");
}


void Commands::botRoll(Client* client, Server* server , std::string target)
{
	timeval tv;
	gettimeofday(&tv, NULL);
	//srand(time(NULL));
	srand(tv.tv_sec ^ tv.tv_usec);
	int result = (rand() % 6) + 1;
	std::ostringstream oss;
	oss << result;
	Channel* channel = server->getChannel(target);
	if (!channel)
		return;

	const std::map<int, Client*>& members = channel->getMembers();
	
	for (std::map<int, Client*>::const_iterator it = members.begin(); it != members.end(); ++it){
		server->sendToClient(it->first, ":RobotIRC!bot@server PRIVMSG " + target + " : " + client->getNickname() + PINK + " 🎲 Just Rolled: " + oss.str() + RESET + "\r\n");
	}
		
}


void Commands::botEightBall(Client* client, Server* server, std::vector<std::string>& args)
{
	srand(time(NULL));
		
	if (args[1] == "!8ball")
	{
		server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + args[0] + " : " + PINK + "Usage: 8BALL <question>" + RESET + "\r\n");
		return;
	}
	const char* answers[] = {
		"It is certain.",
		"Without a doubt.",
		"Yes, definitely.",
		"Most likely.",
		"Signs point to yes.",
		"Try again.",
		"Ask again later.",
		"Cannot predict now.",
		"Don't count on it.",
		"My reply is no.",
		"Very doubtful.",
		"Outlook not so good.",
		"C'est certain, mon ami.",
		"Les astres disent oui.",
		"Impossible, n'insiste pas.",
		"Le destin reste flou...",
		"Kjo nuk do te ndodhe kurre.(This will never happen.)",
		"Yjet jane kunder teje. (The stars are against you.)",
		"Fati eshte i verber. (Fate is blind.)",
		"Mundesia ekziston. (The possibility exists.)"
	};

	Channel* channel = server->getChannel(args[0]);
	if (!channel)
		return;

	const std::map<int, Client*>& members = channel->getMembers();
	int rdm = rand() % 20;
	for (std::map<int, Client*>::const_iterator it = members.begin(); it != members.end(); ++it){
		server->sendToClient(it->first, ":RobotIRC!bot@server PRIVMSG " + args[0] + " :" + PINK + "8 Ball anwsered to " + client->getNickname() + ": " + answers[rdm] + RESET + "\r\n");
	}
}




void Commands::botWeather(Client* client, Server* server, std::vector<std::string>& args, std::string city)
{
	if (args.empty() || city == "")
	{
		server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + args[0] + " :" + PINK + "Usage: WEATHER <city>" + RESET + "\r\n");
		return;
	}

	int sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0)
	{
		server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + args[0] + " :" + PINK + "Could not open socket." + RESET + "\r\n");
		return;
	}
	struct timeval tv;
	tv.tv_sec = 3;
	tv.tv_usec = 0;
	setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
	setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
	struct hostent* host = gethostbyname("wttr.in");
	if (!host)
	{
		close(sockfd);
		server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + args[0] + " :" + PINK + "Could not resolve wttr.in" + RESET + "\r\n");
		return;
	}
	struct sockaddr_in addr;
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(80);
	memcpy(&addr.sin_addr, host->h_addr, host->h_length);
	if (::connect(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0)
	{
		close(sockfd);
		server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + args[0] + " :" + PINK + "Could not connect to wttr.in" + RESET + "\r\n");
		return;
	}
	std::string request = "GET /" + city + "?format=3 HTTP/1.0\r\nHost: wttr.in\r\n\r\n";
	send(sockfd, request.c_str(), request.size(), 0);
	std::string response;
	char buf[512];
	int n;
	while ((n = recv(sockfd, buf, sizeof(buf) - 1, 0)) > 0)
	{
		buf[n] = '\0';
		response += buf;
	}
	close(sockfd);
	size_t pos = response.find("\r\n\r\n");
	if (pos == std::string::npos)
	{
		server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + args[0] + " :" + PINK + "Could not parse response." + RESET + "\r\n");
		return;
	}
	std::string body = response.substr(pos + 4);
	if (body.empty())
		body = "No data found for: " + city;
	server->sendToClient(client->getFd(), ":RobotIRC!bot@server PRIVMSG " + args[0] + " :" + PINK + "Weather: " + body + RESET + "\r\n");
}