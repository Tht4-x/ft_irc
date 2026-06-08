/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asdiallo <asiya040906@gmail.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 16:45:52 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/22 15:53:22 by asdiallo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "sys/socket.h"
#include "Client.hpp"
#include <string>
#include <iostream>
#include <map>

class Server;

class Channel
{
	private:
		std::string _name;
		std::string _topic;
		std::string _key;
		size_t		_usersLimit;		
		bool		_inviteOnly;
		bool		_topicRestricted;
		
		std::map<int, Client*> _members;
		std::map<int, Client*> _operators;
		std::vector<int>		_inviteList;
		 
		
	public:
		Channel(const std::string& name);
		Channel& operator=(const Channel& other);
		~Channel();

		//membres
		void addMember(Client* client);
		void removeMember(int fd);
		bool isMember(int fd) const;
		size_t getMembersCount() const;

		std::map<int, Client*>& getMembers();
		const std::map<int, Client*>& getMembers() const;

		//operateurs
		void addOperator(int fd);
		void removeOperator(int fd);
		bool isOperator(int fd) const;

		//invitations
		void addInvite(int fd);
		bool isInvited(int fd) const;
		void removeInvite(int fd);

		void broadcast(const std::string& message, int exludeFd = -1);
		
		//getter/setters
		const std::string& getName() const;
	
		const std::string&  getTopic() const;
		void setTopic(const std::string& topic);
		
		const std::string& getKey() const;
		void setKey(const std::string& key);
		void clearKey();
		
		size_t getUserLimit() const;
		void setUserLimit(size_t limit);
		void clearUserLimit();
		
		bool isInvitedOnly() const;
		void setInviteOnly(bool val);
		bool isTopicRestricted() const;
		void setTopicRestricted(bool val);

		bool canJoin(Client* client, const std::string& key) const;
};

