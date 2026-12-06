#include <iostream>
#include <string>
#include "PhoneBook.hpp"

int	main(void)
{
	// Le repertoire est une instance de la classe PhoneBook, creee sur la pile
	// (pas de new). Son constructeur s'execute ici, son destructeur a la fin
	// de main : les contacts sont alors "perdus pour toujours".
	PhoneBook	phoneBook;
	std::string	command;

	while (true)
	{
		std::cout << "Enter a command (ADD, SEARCH, EXIT): ";
		// Ctrl+D ferme l'entree : getline echoue, on quitte proprement au
		// lieu de boucler a l'infini.
		if (!std::getline(std::cin, command))
			break ;
		// std::string se compare directement avec == (pas besoin de strcmp).
		if (command == "ADD")
		{
			if (!phoneBook.addContact())
				break ;
		}
		else if (command == "SEARCH")
		{
			if (!phoneBook.search())
				break ;
		}
		else if (command == "EXIT")
			break ;
		// Toute autre saisie est ignoree : on reaffiche simplement le prompt.
	}
	std::cout << std::endl;
	return (0);
}
