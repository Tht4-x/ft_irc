/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 08:29:45 by asdiallo          #+#    #+#             */
/*   Updated: 2026/05/26 21:21:34 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Channel.hpp"

Channel::Channel(const std::string& name): _name(name), _topic(""), _key(""), _usersLimit(0), _inviteOnly(false), _topicRestricted(false)
{}

Channel& Channel::operator=(const Channel& other)
{
    if (this != &other)
    {
        _name = other._name;
        _topic = other._topic;
        _key = other._key;
        _usersLimit = other._usersLimit;
        _inviteOnly = other._inviteOnly;
        _topicRestricted = other._topicRestricted;
        _members = other._members;
        _operators = other._operators;
        _inviteList = other._inviteList;
    }
    return *this;
}

Channel::~Channel()
{
    _members.clear();
    _operators.clear();
    _inviteList.clear();
}

void Channel::addMember(Client* client)
{
    if (!client)
        return;
    _members[client->getFd()] = client;
}

void Channel::removeMember(int fd)
{
    _members.erase(fd);
    _operators.erase(fd);
}

bool Channel::isMember(int fd) const
{
    return (_members.find(fd) != _members.end());
}

size_t Channel::getMembersCount() const
{
    return (_members.size());
}

std::map<int, Client*>& Channel::getMembers()
{
    return (_members);
}

const std::map<int, Client*>& Channel::getMembers() const
{
    return (_members);
}

void Channel::addOperator(int fd)
{
    if (!isMember(fd))
        return ;
    _operators[fd] = _members[fd];
}

void Channel::removeOperator(int fd)
{
    _operators.erase(fd);
}

bool Channel::isOperator(int fd) const
{
    return (_operators.find(fd) != _operators.end());
}

void Channel::addInvite(int fd)
{
    if (isInvited(fd))
        return;
    _inviteList.push_back(fd);
}

bool Channel::isInvited(int fd) const
{
    std::vector<int>::const_iterator it = _inviteList.begin();
    while (it != _inviteList.end())
    {
        if (*it == fd)
            return (true);
        it++;
    }
    return (false);
}

void Channel::removeInvite(int fd)
{
    std::vector<int>::iterator it = _inviteList.begin();
    while (it != _inviteList.end())
    {
        if (*it == fd)
        {
            _inviteList.erase(it);
            return;
        }
        it++;
    }
}

void Channel::broadcast(const std::string& message, int excludeFd)
{
    std::map<int, Client*>::iterator it = _members.begin();
    while (it != _members.end())
    {
        if (it->first != excludeFd)
            send(it->first, message.c_str(), message.size(), 0);
        it++;
    }
}

const std::string& Channel::getName() const
{
    return _name;
}

const std::string& Channel::getTopic() const
{
    return _topic;
}

void Channel::setTopic(const std::string& topic)
{
    _topic = topic;
}

const std::string& Channel::getKey() const
{
    return _key;
}

void Channel::setKey(const std::string& key)
{
    _key = key;
}

void Channel::clearKey()
{
    _key = "";
}

size_t Channel::getUserLimit() const
{
    return _usersLimit;
}

void Channel::setUserLimit(size_t limit)
{
    _usersLimit = limit;
}

void Channel::clearUserLimit()
{
    _usersLimit = 0;
}

bool Channel::isInvitedOnly() const
{
    return _inviteOnly;
}

void Channel::setInviteOnly(bool val)
{
    _inviteOnly = val;
}

bool Channel::isTopicRestricted() const
{
    return _topicRestricted;
}

void Channel::setTopicRestricted(bool val)
{
    _topicRestricted = val;
}

bool Channel::canJoin(Client* client, const std::string& key) const
{
    if (!client)
        return false;
    
    //si deja membre pas besoim de verifier le reste
    if (isMember(client->getFd()))
        return (false);
    
    //channel invite only : doit etre dans la liste d'invitation
    if (_inviteOnly && !isInvited(client->getFd()))
        return false;
    
    //limite d'utilisateurs atteinte si 0 = pas de limite
    if (_usersLimit > 0 && _members.size() >= _usersLimit)
        return false;
    
    //mauvais mot de passe
    if (!_key.empty() && _key != key)
        return false;
    return true;
}
