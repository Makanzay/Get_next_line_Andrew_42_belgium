# *This project has been created as part of the 42 curriculum by lmpolo*

## 📘 Description

**get_next_line** est un projet du cursus 42 dont l’objectif est d’implémenter une fonction en C capable de lire un fichier (ou une entrée standard) **ligne par ligne**, à partir d’un file descriptor.

La fonction principale :

```c
char *get_next_line(int fd);
```

permet de retourner une ligne complète à chaque appel, en gérant efficacement la mémoire et les lectures partielles grâce à l’utilisation de variables statiques.

Ce projet introduit des concepts fondamentaux :

* gestion des buffers avec `read`
* manipulation de chaînes dynamiques
* gestion mémoire (malloc/free)
* utilisation des variables `static`
* gestion des cas limites et robustesse du code

---

## ⚙️ Instructions

### Compilation

Le projet se compile avec les flags obligatoires :

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 *.c
```

`BUFFER_SIZE` peut être modifié pour tester différents comportements :

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 *.c
cc -Wall -Wextra -Werror -D BUFFER_SIZE=9999 *.c
```

---

### Utilisation

Exemple d’utilisation dans un programme :

```c
int fd = open("file.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
```

---

## 🧠 Choix techniques

### 1. Variable statique (stash)

Une variable statique est utilisée pour conserver les données restantes entre chaque appel de la fonction :

```c
static char *stash;
```

Cela permet de gérer les lectures partielles et d’éviter de relire inutilement le fichier.

---

### 2. Lecture incrémentale

La fonction utilise `read()` avec un buffer de taille `BUFFER_SIZE` pour lire progressivement le contenu jusqu’à trouver un caractère `\n` ou atteindre la fin du fichier.

---

### 3. Découpage des données

Les données lues sont :

* concaténées dans le `stash`
* découpées pour extraire une ligne
* le reste est conservé pour l’appel suivant

---

### 4. Fonctions utilitaires

Des fonctions personnalisées ont été implémentées :

* `ft_strlen`
* `ft_strchr`
* `ft_strjoin`
* `ft_substr`

Elles permettent de manipuler les chaînes sans utiliser de librairies externes.

---

### 5. Gestion mémoire

* Chaque allocation est vérifiée
* Les pointeurs inutiles sont libérés
* Aucun memory leak n’est toléré

---

## 🚨 Cas particuliers gérés

* fichiers vides
* fichiers sans `\n` final
* lignes très longues
* `BUFFER_SIZE` petit ou très grand
* file descriptor invalide
* lecture depuis `stdin`
* erreurs de `read`
* allocations échouées

---

## ⭐ Bonus

### Fonctionnalités ajoutées

* gestion de plusieurs file descriptors simultanément
* utilisation d’une seule variable statique

Exemple :

```c
get_next_line(fd1);
get_next_line(fd2);
get_next_line(fd1);
```

Chaque descripteur conserve son propre état de lecture.

---

## 🧪 Tests

Le projet a été testé avec :

* différents `BUFFER_SIZE` (1, 42, 9999)
* fichiers de tailles variées
* lignes très longues
* fichiers sans newline
* entrées standard
* tests mémoire avec `valgrind`

---

## 📚 Resources

* Documentation officielle de `read` (man 2 read)
* Documentation C standard
* Discussions entre pairs (peer-learning)

### Utilisation de l’IA

L’IA a été utilisée uniquement pour :

* clarifier les exigences du sujet
* structurer l’approche du projet
* vérifier la compréhension des concepts

Aucun code n’a été copié directement sans compréhension.

---

## 🏁 Conclusion

Ce projet permet de renforcer des compétences essentielles en C, notamment la gestion mémoire, la manipulation de buffers et la conception de fonctions robustes. Il constitue une base importante pour les projets suivants du cursus 42.

