#include "Contact.hpp"

// "Contact::" indique que la fonction appartient a la classe Contact
// (operateur de resolution de portee ::).

// Les std::string se construisent toutes seules (chaine vide) : rien a faire.
Contact::Contact(void)
{
}

Contact::~Contact(void)
{
}

/* ---------------------------- Setters ---------------------------- */

void	Contact::setFirstName(const std::string &value)
{
	_firstName = value;
}

void	Contact::setLastName(const std::string &value)
{
	_lastName = value;
}

void	Contact::setNickname(const std::string &value)
{
	_nickname = value;
}

void	Contact::setPhoneNumber(const std::string &value)
{
	_phoneNumber = value;
}

void	Contact::setDarkestSecret(const std::string &value)
{
	_darkestSecret = value;
}

/* ---------------------------- Getters ---------------------------- */
// On renvoie une reference constante : pas de copie, et l'appelant ne peut
// pas modifier l'attribut prive a travers elle.

const std::string	&Contact::getFirstName(void) const
{
	return (_firstName);
}

const std::string	&Contact::getLastName(void) const
{
	return (_lastName);
}

const std::string	&Contact::getNickname(void) const
{
	return (_nickname);
}

const std::string	&Contact::getPhoneNumber(void) const
{
	return (_phoneNumber);
}

const std::string	&Contact::getDarkestSecret(void) const
{
	return (_darkestSecret);
}
