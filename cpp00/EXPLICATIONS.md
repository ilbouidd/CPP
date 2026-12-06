# CPP Module 00 : explications (ex00 et ex01)

> Le sujet insiste : pendant la soutenance, il faut savoir **expliquer chaque ligne**
> et parfois **modifier le code en direct**. Lis ce document, relis le code commenté,
> puis essaie de le **réécrire seul sans regarder**. C'est ça qui te fera progresser
> (et réussir les exams, où l'IA n'est pas disponible).

---

## Règles du sujet à connaître

| Règle | Ce que ça veut dire |
|---|---|
| `c++ -Wall -Wextra -Werror` + `-std=c++98` | On compile en C++98 (pas de `auto`, `nullptr`, etc.). Les Makefile l'ajoutent. |
| `printf`, `malloc`, `free` interdits | On utilise `std::cout` et `new`/`delete` (et ici pas de `new` du tout). |
| `using namespace std;` interdit | On écrit toujours `std::cout`, `std::string`… |
| STL interdite (vector, map, `<algorithm>`) | Dans le PhoneBook, on utilise un **tableau classique** `Contact _contacts[8]`. `std::string` est autorisée. |
| Pas de code dans les headers | Les `.hpp` ne contiennent que les **déclarations** ; le code est dans les `.cpp`. |
| Include guards obligatoires | `#ifndef X_HPP / #define X_HPP / #endif` dans chaque header. |
| Noms de classes en UpperCamelCase | `PhoneBook` → `PhoneBook.hpp` / `PhoneBook.cpp`. |

---

## Ex00 : Megaphone

**But :** afficher les arguments en majuscules, collés les uns aux autres.
Sans argument, afficher `* LOUD AND UNBEARABLE FEEDBACK NOISE *`.

### Notions C++ utilisées

- **`#include <iostream>`** remplace `<stdio.h>`. Il fournit `std::cout` (sortie standard).
- **`std::`** est un *namespace* (espace de noms) : toute la bibliothèque standard est rangée
  dedans, pour éviter les conflits de noms avec ton propre code.
- **`std::cout << x`** : on « pousse » `x` dans le flux de sortie. On peut enchaîner :
  `std::cout << "a" << 42 << std::endl;`. Pas besoin de `%d`/`%s` : `cout` connaît le type.
- **`std::endl`** : écrit `'\n'` et vide le buffer (flush).
- **`std::toupper`** (de `<cctype>`) : version C++ de `toupper`. Elle renvoie un `int`,
  donc on le convertit en `char`, sinon `cout` afficherait un **nombre** (ex. `83` au lieu de `S`).
- **`static_cast<char>(...)`** : le cast « à la C++ ». Plus lisible et plus sûr que `(char)x`.
  Le cast en `unsigned char` avant `toupper` évite un comportement indéfini avec les
  caractères accentués (valeurs négatives).

### Pourquoi les arguments sont collés ?

Dans l'exemple : `./megaphone Damnit " ! " "Sorry..."` donne `DAMNIT ! SORRY...`.
Les espaces viennent de l'argument `" ! "` lui-même : le programme n'ajoute rien entre les arguments.

### Test

```bash
cd cpp00/ex00 && make && ./megaphone "shhhhh... I think the students are asleep..."
```

---

## Ex01 : My Awesome PhoneBook

### Architecture

```
main.cpp        boucle des commandes (ADD / SEARCH / EXIT)
PhoneBook.hpp/.cpp   classe PhoneBook : tableau de 8 Contact + logique ADD/SEARCH
Contact.hpp/.cpp     classe Contact : les 5 champs + getters/setters
```

### Notion 1 : la classe

Une **classe** est comme une `struct` du C, mais qui contient aussi des **fonctions**
(appelées *fonctions membres* ou *méthodes*). Une variable de ce type est un **objet**
(ou *instance*) : `PhoneBook phoneBook;` crée une instance de `PhoneBook`.

### Notion 2 : `private` / `public` (l'encapsulation)

- `private` : accessible **seulement** depuis les méthodes de la classe.
  Les 5 champs du contact sont privés : personne ne peut les modifier « par erreur ».
- `public` : accessible de partout. Ce sont les fonctions que les autres peuvent appeler
  (getters, setters, `addContact`, `search`).

Le sujet le dit : *ce qui ne sert qu'à l'intérieur de la classe est private, ce qui sert
dehors est public.* Par exemple, `_displayTable()` ne sert qu'à `search()`, donc elle est privée.

> Convention : le `_` devant un nom (`_count`) signale un membre privé. Ce n'est pas obligatoire.

### Notion 3 : getters / setters

Comme les attributs sont privés, on passe par des fonctions :
- `setFirstName(value)` pour écrire ;
- `getFirstName()` pour lire.

### Notion 4 : constructeur, destructeur, liste d'initialisation

- **Constructeur** `PhoneBook()` : appelé automatiquement à la création de l'objet.
- **Destructeur** `~PhoneBook()` : appelé automatiquement quand l'objet est détruit
  (ici à la fin de `main`, d'où « les contacts sont perdus pour toujours »).
- **Liste d'initialisation** :
  ```cpp
  PhoneBook::PhoneBook(void) : _count(0), _next(0) {}
  ```
  Les attributs sont initialisés **avant** le corps `{}`. C'est la bonne pratique en C++.

### Notion 5 : `const` partout

- `const std::string &value` en paramètre : **référence** (pas de copie) **constante**
  (la fonction ne peut pas la modifier).
- `getFirstName() const` : le `const` après les parenthèses signifie « cette méthode ne
  modifie pas l'objet ». C'est obligatoire pour pouvoir l'appeler depuis `search() const`.

### Notion 6 : `Classe::fonction`

Dans le `.cpp`, on écrit `void PhoneBook::search()` : `::` dit « la fonction `search`
qui appartient à `PhoneBook` ».

### Notion 7 : `static`

- `static const int MAX_CONTACTS = 8;` dans la classe : une constante **partagée par la
  classe**, pas une copie par objet. Elle sert de taille au tableau.
- `static` sur une fonction libre dans un `.cpp` (`readField`, `truncate`) : la fonction
  n'est visible que dans ce fichier.

### Le remplacement du plus ancien contact (9e contact)

On utilise `_next`, l'indice de la prochaine case à écrire :

```cpp
_next = (_next + 1) % MAX_CONTACTS;   // 0,1,2,...,7,0,1,...
```

On remplit les cases dans l'ordre, donc quand on revient à 0, la case 0 contient
**le plus ancien** contact : il est remplacé. `_count` monte jusqu'à 8 puis ne bouge plus.

### Lire l'entrée : `std::getline`

```cpp
std::getline(std::cin, str);
```
- lit **toute la ligne**, espaces compris (`std::cin >> str` s'arrêterait au premier espace,
  donc « hates C » ne serait pas lu en entier) ;
- renvoie `false` si l'entrée est fermée (**Ctrl+D**). On le vérifie partout pour quitter
  proprement. Sans cette vérification, le programme boucle à l'infini : c'est un test
  classique en évaluation.

### L'affichage SEARCH avec `<iomanip>`

```cpp
std::cout << std::right << std::setw(10) << "index" << "|";
```
- `std::setw(10)` : la **prochaine** valeur prend 10 caractères (complétée par des espaces).
  Il ne s'applique qu'à **une** valeur : on le répète pour chaque colonne.
- `std::right` : alignement à droite.
- Texte trop long : `truncate()` garde 9 caractères et ajoute `.` → `Jean-Chri.`

### Index invalide (« comportement pertinent »)

Un index valide est **un seul chiffre** entre `0` et `_count - 1` (il y a au maximum 8 contacts).
Tout le reste (`""`, `abc`, `12`, `-1`, `9`) affiche `Invalid index.` puis on revient au menu.

### Champs vides

`readField()` redemande tant que la saisie est vide : un contact ne peut pas avoir de champ vide.
On lit les 5 champs **avant** de les enregistrer : si Ctrl+D arrive au milieu, aucun contact
incomplet n'est sauvegardé.

### Test

```bash
cd cpp00/ex01 && make && ./phonebook
```

---

## Questions classiques en soutenance

1. **Différence entre `class` et `struct` en C++ ?** Seulement la visibilité par défaut :
   `private` pour `class`, `public` pour `struct`.
2. **Pourquoi pas de `new` ?** Le sujet interdit l'allocation dynamique : le tableau
   `Contact _contacts[8]` est dans l'objet `PhoneBook`, lui-même sur la pile.
3. **Que se passe-t-il au 9e contact ?** Il remplace le plus ancien (indice 0), puis le 10e
   remplace l'indice 1, etc.
4. **Pourquoi `getline` et pas `cin >>` ?** Pour lire les espaces.
5. **Que fait `const` après une méthode ?** Elle promet de ne pas modifier l'objet.
6. **À quoi servent les include guards ?** À éviter une double inclusion du même header.
7. **Que fait Ctrl+D ?** Ferme l'entrée standard (EOF). Le programme quitte proprement.

## Exercices pour t'entraîner (type « modification en soutenance »)

- Refuser un numéro de téléphone qui contient autre chose que des chiffres.
- Ajouter une 5e colonne « phone » dans le tableau de SEARCH.
- Accepter aussi les commandes en minuscules (`add`, `search`, `exit`).
