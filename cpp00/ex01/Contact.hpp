// "Include guard" : empeche que ce fichier soit inclus deux fois dans la meme
// unite de compilation (sinon : erreur "redefinition of class Contact").
// Le sujet l'exige (sinon note = 0).
#ifndef CONTACT_HPP
# define CONTACT_HPP

// Le header doit inclure tout ce dont il a besoin (il utilise std::string).
# include <string>

// Une classe = un type qui regroupe des donnees (attributs) et des fonctions
// qui agissent dessus (fonctions membres / methodes).
class Contact
{
	// private : accessible uniquement depuis les fonctions membres de Contact.
	// Les donnees sont cachees (encapsulation) : on ne peut les modifier que
	// via les fonctions publiques, ce qui permet de controler ce qui y entre.
	private:
		std::string	_firstName;
		std::string	_lastName;
		std::string	_nickname;
		std::string	_phoneNumber;
		std::string	_darkestSecret;

	// public : accessible depuis n'importe ou (main, PhoneBook, ...).
	public:
		// Constructeur : appele automatiquement a la creation d'un objet.
		Contact(void);
		// Destructeur : appele automatiquement a sa destruction.
		~Contact(void);

		// Setters. On passe les strings par "reference constante" :
		//  - reference (&) : pas de copie de la string, on travaille sur l'original
		//  - const : la fonction promet de ne pas modifier l'argument
		void	setFirstName(const std::string &value);
		void	setLastName(const std::string &value);
		void	setNickname(const std::string &value);
		void	setPhoneNumber(const std::string &value);
		void	setDarkestSecret(const std::string &value);

		// Getters. Le "const" APRES les parentheses signifie que cette
		// methode ne modifie pas l'objet. Elle peut donc etre appelee sur un
		// Contact const (ex : dans PhoneBook::search() const).
		const std::string	&getFirstName(void) const;
		const std::string	&getLastName(void) const;
		const std::string	&getNickname(void) const;
		const std::string	&getPhoneNumber(void) const;
		const std::string	&getDarkestSecret(void) const;
};

#endif
