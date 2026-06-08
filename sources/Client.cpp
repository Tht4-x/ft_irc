/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 02:05:05 by dancel            #+#    #+#             */
/*   Updated: 2026/05/27 15:17:08 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

// CONSTRUCTORS :
//===============

Client::Client(int fd) :_fd(fd), _authenticated(false), _registered(false)
{
//	std::cout << YELLOW << "Client is created." << RESET << std::endl;
}

//Client::Client() {
//	std::cout << YELLOW << "Client is created." << RESET << std::endl;}

Client::Client(const Client& other) {
	(void)other;
	std::cout << YELLOW << "Client is copied." << RESET << std::endl;}

Client	&Client::operator=(const Client &other) {
	if (this == &other)
		return (*this);
	std::cout << YELLOW << "Client is replaced." << RESET << std::endl;
	return (*this);}

Client::~Client() {
	std::cout << YELLOW << "Client is deconstructed." << RESET << std::endl;}

// GETTER :
	std::string Client::getNickname() const
	{
		return _nickname;
	}
	
	std::string Client::getUsername() const
	{
		return _username;
	}

	std::string Client::getRealname() const
	{
		return _realname;
	}

	bool Client::isAuthentificated() const
	{
		return _authenticated;
	}

	bool Client::isRegistered() const
	{
		return _registered;
	}

	int Client::getFd() const
	{
		return _fd;
	}

	std::vector<std::string> Client::getJoinedChannels() const
	{
		return _joinedChannels;
	}

	std::string& Client::getBuffer() {return _buffer;}
	

//SETTER :

	void Client::setNickname(const std::string &nickname)
	{
		_nickname = nickname;
	}

	void Client::setUsername(const std::string &username)
	{
		_username = username;
	}

	void Client::setRealname(const std::string &realname)
	{
		_realname = realname;
	}

	void Client::setAutenticated(bool value)
	{
		_authenticated = value;
	}

	void Client::setRegistered(bool value)
	{
		_registered = value;
	}	

	void Client::appendBuffer(const std::string& data) {_buffer += data;}
	
// METHODS :

	void Client::addChannel(const std::string &channelName)
	{
		if (!isInChannel(channelName))
			_joinedChannels.push_back(channelName);
	}

	void Client::removeChannel(const std::string &channelName)
	{
		std::vector<std::string>::iterator it = std::find(_joinedChannels.begin(), _joinedChannels.end(), channelName);
		if (it != _joinedChannels.end())
			_joinedChannels.erase(it);
	}
	
	bool Client::isInChannel(const std::string &channelName) const
	{
		return std::find(
			_joinedChannels.begin(), 
			_joinedChannels.end(),
			channelName) != _joinedChannels.end();
	
	}

