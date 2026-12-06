#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include <string>
# include "Contact.hpp"

class PhoneBook
{
	private:
		// Tableau statique de 8 contacts : pas de "new", donc pas
		// d'allocation dynamique (interdite par le sujet).
		// "static const" dans la classe : une constante partagee par toute la
		// classe. En C++98, on peut l'initialiser ici car c'est un entier.
		static const int	MAX_CONTACTS = 8;
		Contact				_contacts[MAX_CONTACTS];
		int					_count;	// nombre de contacts enregistres (0 a 8)
		int					_next;	// case ou ecrire le prochain contact

		// Fonctions "outils" utilisees seulement a l'interieur de la classe
		// -> private (comme le demande le sujet).
		void	_displayTable(void) const;
		void	_displayContact(int index) const;

	public:
		PhoneBook(void);
		~PhoneBook(void);

		// Renvoient false si l'entree standard est fermee (Ctrl+D),
		// pour que main() puisse quitter proprement.
		bool	addContact(void);
		bool	search(void) const;
};

#endif
