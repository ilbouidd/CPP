#include "PhoneBook.hpp"
#include <iostream>	// std::cout, std::cin, std::getline
#include <iomanip>	// std::setw, std::right (exige par le sujet)

/* ===================== Fonctions utilitaires ======================= */
// "static" sur une fonction libre = visible seulement dans ce fichier .cpp.
// Elles ne font pas partie de la classe, ce sont de simples helpers.

// Affiche "prompt", lit une ligne et recommence tant qu'elle est vide.
// Renvoie false si on atteint la fin de l'entree (Ctrl+D).
static bool	readField(const std::string &prompt, std::string &out)
{
	while (true)
	{
		std::cout << prompt;
		// std::getline lit TOUTE la ligne (espaces compris), contrairement a
		// "std::cin >> str" qui s'arrete au premier espace.
		// Elle renvoie le flux ; un flux en erreur/EOF s'evalue a false.
		if (!std::getline(std::cin, out))
			return (false);
		if (!out.empty())
			return (true);
		std::cout << "This field can't be empty." << std::endl;
	}
}

// Prepare un texte pour une colonne de 10 caracteres :
// s'il est trop long, on garde 9 caracteres et on ajoute un '.'.
static std::string	truncate(const std::string &str)
{
	if (str.length() > 10)
		return (str.substr(0, 9) + ".");
	return (str);
}

/* ===================== Constructeur / Destructeur =================== */

// Liste d'initialisation (": _count(0), _next(0)") : les attributs sont
// initialises AVANT d'entrer dans le corps du constructeur. C'est la maniere
// recommandee en C++ (et l'un des themes de ce module).
PhoneBook::PhoneBook(void) : _count(0), _next(0)
{
}

PhoneBook::~PhoneBook(void)
{
}

/* ================================ ADD =============================== */

bool	PhoneBook::addContact(void)
{
	std::string	firstName, lastName, nickname, phone, secret;

	// On lit tous les champs AVANT de toucher au repertoire : si
	// l'utilisateur fait Ctrl+D au milieu, aucun contact a moitie rempli
	// n'est enregistre.
	if (!readField("First name: ", firstName)
		|| !readField("Last name: ", lastName)
		|| !readField("Nickname: ", nickname)
		|| !readField("Phone number: ", phone)
		|| !readField("Darkest secret: ", secret))
		return (false);

	// _contacts[_next] est un objet Contact : on appelle ses setters.
	Contact	&contact = _contacts[_next];
	contact.setFirstName(firstName);
	contact.setLastName(lastName);
	contact.setNickname(nickname);
	contact.setPhoneNumber(phone);
	contact.setDarkestSecret(secret);

	// Tampon circulaire : apres la case 7 on revient a 0.
	// Comme on remplit dans l'ordre 0,1,...,7, la case 0 est la plus ancienne :
	// le 9e contact remplace bien le plus vieux, le 10e le suivant, etc.
	_next = (_next + 1) % MAX_CONTACTS;
	if (_count < MAX_CONTACTS)
		_count++;
	std::cout << "Contact saved." << std::endl;
	return (true);
}

/* =============================== SEARCH ============================= */

void	PhoneBook::_displayTable(void) const
{
	// std::setw(10) : la PROCHAINE valeur affichee occupe 10 caracteres.
	// std::right   : elle est alignee a droite (on complete avec des espaces
	//                a gauche). setw ne s'applique qu'a une seule valeur,
	//                il faut donc le repeter pour chaque colonne.
	std::cout << std::right
			  << std::setw(10) << "index" << "|"
			  << std::setw(10) << "first name" << "|"
			  << std::setw(10) << "last name" << "|"
			  << std::setw(10) << "nickname" << std::endl;
	for (int i = 0; i < _count; i++)
	{
		std::cout << std::setw(10) << i << "|"
				  << std::setw(10) << truncate(_contacts[i].getFirstName()) << "|"
				  << std::setw(10) << truncate(_contacts[i].getLastName()) << "|"
				  << std::setw(10) << truncate(_contacts[i].getNickname())
				  << std::endl;
	}
}

void	PhoneBook::_displayContact(int index) const
{
	const Contact	&c = _contacts[index];

	std::cout << "First name: " << c.getFirstName() << std::endl;
	std::cout << "Last name: " << c.getLastName() << std::endl;
	std::cout << "Nickname: " << c.getNickname() << std::endl;
	std::cout << "Phone number: " << c.getPhoneNumber() << std::endl;
	std::cout << "Darkest secret: " << c.getDarkestSecret() << std::endl;
}

bool	PhoneBook::search(void) const
{
	std::string	input;

	if (_count == 0)
	{
		std::cout << "The phonebook is empty." << std::endl;
		return (true);
	}
	_displayTable();

	std::cout << "Index: ";
	if (!std::getline(std::cin, input))
		return (false);

	// Il y a au maximum 8 contacts, donc un index valide est UN seul chiffre
	// entre 0 et _count - 1. Tout le reste ("", "abc", "12", "-1", " 3")
	// est refuse avec un message : c'est notre "comportement pertinent".
	if (input.length() != 1 || input[0] < '0' || input[0] >= '0' + _count)
	{
		std::cout << "Invalid index." << std::endl;
		return (true);
	}
	_displayContact(input[0] - '0');
	return (true);
}
