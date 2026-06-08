/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dancel <dancel@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 15:24:11 by dancel            #+#    #+#             */
/*   Updated: 2026/05/26 20:57:55 by dancel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void	closeSignal(int signal)
{
	std::cout << YELLOW << "\nServer closed properly (SIG" <<  signal << " detected)" << RESET << std::endl;
	Server::sigstop = true;	
}

bool	invalid_input(char *port, char *password) {
	(void)port; //doit etre entre 1024 et 65535
	int i = -1;
	
	if (port[0] == '\0' || password[0] == '\0')
		return (1);
	while (port[++i]) {
		if (port[i] < 48 || port[i] > 57)
			return (1);
	}
	if (atoi(port) < 1024 || atoi(port) > 65535)
		throw std::runtime_error("Port allowed range is [1024 - 65535]");
	return (0);
}

int 	main(int ac, char** av)
{
	std::signal(SIGINT, closeSignal);
   	std::signal(SIGQUIT, closeSignal);
	try {
		if (ac != 3 || invalid_input(av[1], av[2]))
			throw std::runtime_error("usage : ./ircserv <port> <password>");
		
		Server	server(std::atoi(av[1]), av[2]);
		server.ServerInit();
		}
	catch(const std::exception& e) {
		std::cerr << RED << "/!\\ Error /!\\\n" << e.what() << RESET << std::endl;
		}
	return (0);
}

