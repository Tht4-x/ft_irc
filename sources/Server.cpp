/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 02:05:05 by dancel            #+#    #+#             */
/*   Updated: 2026/06/06 15:11:03 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Commands.hpp"
#include "Server.hpp"

// CONSTRUCTORS :
//===============

bool Server::sigstop = false;

Server::Server(int port, std::string password) : _port(port), _password(password) {
    _server_fd = socket(AF_INET, SOCK_STREAM, 0); //AF_INET = IPV4 et SOCK_STREAM = TCP
	if (_server_fd < 0)
        throw std::runtime_error(strerror(errno));
	_adresse.sin_family = AF_INET;
	_adresse.sin_addr.s_addr = INADDR_ANY; // accepte adresse 0.0.0.0
	_adresse.sin_port = htons(_port);
	int en = 1;
	if (setsockopt(_server_fd, SOL_SOCKET, SO_REUSEADDR, &en, sizeof(en)) < 0) 
    	throw std::runtime_error(strerror(errno));
	if (fcntl(_server_fd, F_SETFL, O_NONBLOCK) < 0)
    	throw std::runtime_error(strerror(errno));
    if (bind(_server_fd, (sockaddr*)&_adresse, sizeof(_adresse)) < 0) 
        throw std::runtime_error(strerror(errno));
    if (listen(_server_fd, 5) < 0)
		throw std::runtime_error(strerror(errno));
	struct pollfd pfd;
	memset(&pfd, 0, sizeof(pfd));
	pfd.fd = _server_fd;
	pfd.events = POLLIN;
	_fds.push_back(pfd);
	this->displayRocket();
}

Server::~Server() {
//	std::cout << YELLOW << "Server is deconstructed." << RESET << std::endl;
	closeServer();
}

// SETTER / GETTER :
//===================
int	    			Server::getport() {return(_port);}
std::string			Server::getpassword() {return(_password);}
int					Server::getserverfd() {return(_server_fd);}

// METHODS :
//==========

void		Server::ServerInit() {
    while (!sigstop)
    {
        if (poll(&_fds[0], _fds.size(), -1) < 0) {
            if (errno == EINTR) //si recoit un signal
                continue;
            break;}
		for (size_t i = 0; i < _fds.size(); i++){
			if (_fds[i].revents & POLLIN) {
				if (_fds[i].fd == _server_fd)
					acceptClient();
				else {
					handleClient(_fds[i].fd);}
					if (i < _fds.size() && _fds[i].fd != _server_fd && !getClient(_fds[i].fd))
                		i--;
				}
		}
	}
}

void		Server::acceptClient()
{
	sockaddr_in clientAdresse;
   	socklen_t 	size = sizeof(clientAdresse);
   	int client_fd = accept(_server_fd, (sockaddr*)&clientAdresse, &size);
   	if (client_fd < 0)
   	   return ;
	fcntl(client_fd, F_SETFL, O_NONBLOCK);
 	struct pollfd pfd;
	memset(&pfd, 0, sizeof(pfd));
    pfd.fd     = client_fd;
    pfd.events = POLLIN;
    _fds.push_back(pfd);

	Client* newClient = new Client(client_fd);
	_clients[client_fd] = newClient;
	
    std::cout << GREEN << "New client connected ! fd = " << client_fd << RESET << std::endl;
}

void		Server::handleClient(int fd)
{
	char buff[IRC_BUFFER_SIZE];
    memset(buff, 0, sizeof(buff));
	int status = recv(fd, buff, sizeof(buff) - 1, 0);
	if (status <= 0)
    {
		if (errno == EAGAIN)
			return ;
		disconnectClient(fd);
		if (status == 0)
        	std::cout << RED << "Client fd=" << fd << " disconnected." << RESET << std::endl;
		if (status < 0)
			std::cout << RED << "Error on fd " << fd << RESET << std::endl;
        return;
    }
	Client* client = getClient(fd);
	if (!client)
		return;
	client->appendBuffer(std::string(buff, status));
	std::string& buff2 = client->getBuffer();
	size_t pos;
    while ((pos = buff2.find("\r\n")) != std::string::npos)
    {
        std::string line = buff2.substr(0, pos);
        buff2.erase(0, pos + 2);
        if (!line.empty()){
            Commands::execute(line, client, this);
			if (!getClient(fd))
				return;
			std::cout << CYAN << client->getNickname() << " (FD" << fd << ") : " << RESET << line << std::endl;
		}
    }
}

void 	Server::disconnectClient(int fd)
{
    for (size_t i = 0; i < _fds.size(); i++) {
        if (_fds[i].fd == fd) {
            _fds.erase(_fds.begin() + i);
            break;
		}
	}
	Client* client = getClient(fd);
    if (client) {
    	const std::vector<std::string>& chans = client->getJoinedChannels();
    	for (size_t i = 0; i < chans.size(); i++) {
        	Channel* chan = getChannel(chans[i]);
        	if (chan)
				chan->removeMember(fd);
    	}
    	delete client;
        _clients.erase(fd);
    }
	close(fd);
}

void	Server::closeServer()
{
	while (!_clients.empty())
		disconnectClient(_clients.begin()->first);
	while (!_channels.empty())
		removeChannel(_channels.begin()->first);
}

void		Server::displayRocket() {
	std::cout
		<< CYAN  << "               /\\\n"
		<< CYAN  << "              /  \\\n"
		<< CYAN  << "             /____\\\n"
		<< WHITE   << "             |    |\n"
		<< WHITE   << "             |" << PINK << "IRC " << WHITE << "|\n"
		<< WHITE   << "             |    |\n"
		<< WHITE   << "             |    |\n"
		<< WHITE   << "            /| |  |\\\n"
		<< WHITE   << "           /_|_|__|_\\\n"
		<< YELLOW << "              /\\/\\\n"
		<< YELLOW << "             / /\\ \\\n"
		<< YELLOW << "            /_/  \\_\\\n"
		<< RED    << "               ##\n"
		<< RED    << "               ##\n"
		<< RED    << "              ####\n"
		<< RED    << "             ######\n"
		<< GREEN  << "       Server is launched.\n"
		<< RESET  << "   Port : " << _port << " | Password : " << _password << std::endl;	
}


//--------//
//COMMANDS//
//--------//

const std::map<int, Client*>& Server::getClients() const
{
	return _clients;
}

Client* Server::getClient(int fd)
{
	std::map<int, Client*>::iterator it = _clients.find(fd);
	if (it != _clients.end())
		return it->second;
	return NULL;
}

Channel* Server::getChannel(const std::string& name)
{
	std::map<std::string, Channel*>::iterator it = _channels.find(name);
	if (it != _channels.end())
		return it->second;
	return NULL;
}

void Server::addChannel(const std::string& name)
{
	if (!getChannel(name))
		_channels[name] = new Channel(name);
}

void Server::removeChannel(const std::string& name)
{
	std::map<std::string, Channel*>::iterator it = _channels.find(name);
	if (it != _channels.end())
	{
		delete it->second;
		_channels.erase(it);
	}
}

void Server::sendToClient(int fd, const std::string& message)
{
	std::cout << CYAN << "To " << this->getClient(fd)->getNickname() << " : " << YELLOW << message << RESET;
    size_t total = 0;
    size_t len = message.size();
    while (total < len)
    {
        int sent = send(fd, message.c_str() + total, len - total, 0);
        if (sent < 0)
        {
            if (errno == EAGAIN)
				continue;
			std::cout << std::string(YELLOW) << "Error while sending buffer to " << this->getClient(fd)->getNickname() << RESET;
            break;
        }
        total += sent;
    }
}
