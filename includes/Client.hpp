/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 15:46:52 by dancel            #+#    #+#             */
/*   Updated: 2026/05/26 19:10:24 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <vector>
#include <string>

class Client
{
private:
	int			_fd;
//	bool 		_is_operator;
	
//user info
	std::string	_nickname;
	std::string	_username;
	std::string	_realname;
	bool		_authenticated;
	bool		_registered;
	std::string	_buffer;
	std::vector<std::string> _joinedChannels;


public:
	Client(int fd);
	Client(const Client &other);
	Client	&operator=(const Client &other);
	~Client();

	//Getters
	std::string		getNickname() const;
	std::string		getUsername() const;
	std::string		getRealname() const;
	bool			isAuthentificated() const;
	bool			isRegistered() const;
	int				getFd() const;
	std::vector<std::string> getJoinedChannels() const;
	std::string& 	getBuffer();

	//Setters
	void setNickname(const std::string &nickname);
	void setUsername(const std::string &username);
	void setRealname(const std::string &realname);
	void setAutenticated(bool value);
	void setRegistered(bool value);
	void appendBuffer(const std::string& data);
	
	//methodes
	void addChannel(const std::string &channelName);
	void removeChannel(const std::string &channelName);
	bool isInChannel(const std::string &channelName) const;
};
