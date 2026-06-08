/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 01:55:03 by dancel            #+#    #+#             */
/*   Updated: 2026/05/31 17:28:46 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Channel.hpp"
#include <string>
#include <cstring>
#include <cerrno>
#include <iostream>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <poll.h>
#include <csignal>
#include <cctype>
#include <algorithm>
#include <map>

#include "Client.hpp"

#define BLACK	 "\033[30m"
#define RED	   "\033[31m"
#define GREEN	 "\033[32m"
#define YELLOW	"\033[33m"
#define BLUE	  "\033[34m"
#define PINK   "\033[35m"
#define CYAN	  "\033[36m"
#define WHITE	 "\033[37m"
#define RESET	 "\033[0m"

#define IRC_BUFFER_SIZE 1024

class Channel;

class Server
{
private:
	int 								_port;
	std::string 						_password;
	int                         		_server_fd;
	std::vector<struct pollfd>			_fds;
	std::map<int, Client*>				_clients;
	std::map<std::string, Channel*> 	_channels;
	sockaddr_in 						_adresse;

public:

// CONSTRUCTORS :
//===============
	Server(int port, std::string password);
	~Server();

	static bool				sigstop;

// SETTER / GETTER :
//===================
	int				getport();
	std::string 	getpassword();
	int				getserverfd();
	Client*			getClient(int fd);
	const std::map<int, Client*>& getClients() const;
	Channel*		getChannel(const std::string& name);
	void			addChannel(const std::string& name);
	void			removeChannel(const std::string& name);
	void			sendToClient(int fd, const std::string& message);
	
// METHODS :
//==========	
	void			ServerInit();
	void			displayRocket();
	void			acceptClient();
	void			handleClient(int fd);
	void 			disconnectClient(int fd);
	void			closeServer();
};
