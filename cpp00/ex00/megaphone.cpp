// <iostream> remplace <stdio.h> : il fournit std::cout (sortie standard).
// <cctype> est la version C++ de <ctype.h> : il fournit std::toupper.
#include <iostream>
#include <cctype>

// argc = nombre d'arguments (le nom du programme compte pour 1)
// argv = tableau de chaines C (char *) contenant ces arguments
int main(int argc, char **argv)
{
	// Aucun argument : on affiche le message par defaut.
	if (argc == 1)
	{
		// std::cout est un "flux" de sortie. L'operateur << "pousse"
		// des donnees dans ce flux. std::endl ajoute '\n' et vide le buffer.
		std::cout << "* LOUD AND UNBEARABLE FEEDBACK NOISE *" << std::endl;
		return (0);
	}

	// On parcourt chaque argument (on commence a 1 pour sauter le nom du programme)
	for (int i = 1; i < argc; i++)
	{
		// Puis chaque caractere de l'argument, jusqu'au '\0' final
		for (int j = 0; argv[i][j] != '\0'; j++)
		{
			// std::toupper attend un unsigned char converti en int (sinon
			// comportement indefini avec les caracteres negatifs). Il renvoie
			// un int, qu'on reconvertit en char pour que cout affiche une lettre
			// et non un nombre.
			// static_cast<> est la facon "C++" de faire un cast, plus explicite
			// et plus sure que le cast C (char)x.
			std::cout << static_cast<char>(
				std::toupper(static_cast<unsigned char>(argv[i][j])));
		}
	}
	// Les arguments sont colles sans espace : c'est ce que montre l'exemple
	// du sujet ("Damnit" " ! " -> "DAMNIT ! ").
	std::cout << std::endl;
	return (0);
}
