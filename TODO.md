# mikusay — TODO

## État actuel
- Marche pour 1 ligne de texte courte (`"OMG IT MIGU !"`), bulle alignée.
- Compilation de test (WSL) :
  `cc custom.c -o custom -Wall -Wextra -fsanitize=address -fsanitize=undefined -g`
- Ajouter `-O1` pour mieux détecter les variables non initialisées.

## Choix à faire
- [ ] Option 2 : finir une v1 « 1 ligne », textes longs en v2
- [ ] Option 4 : réécrire `format_string` à zéro, avec un plan papier d'abord

## v1 — 1 ligne (rapide)
- [ ] Initialiser `spacing_left` et `spacing_right` (cas où le `if` est faux)
- [ ] Formule ligne 89 : tester avec un texte de longueur paire (ex. `"MIKU"`)
- [ ] Ligne 90 : vérifier la priorité de `!` et `%`
- [ ] Supprimer les lignes `null` (`char *null = "\0"` + son `strcpy`) : inutiles maintenant
- [ ] Ajouter `free(buf)` quand le texte n'est plus utilisé
- [ ] Lire le texte depuis `argv` : `./mikusay "OMG IT MIGU !"`
- [ ] Nettoyage : commentaires morts, `sizeof(char)` (vaut toujours 1), `printf("tour ...")` de debug

## Structure (avant la v2)
- [ ] Variable `pos` = position d'écriture dans `buf`.
      Après chaque écriture : `pos += nombre de caractères écrits`.
      Remplace tous les `buf + strlen(buf) + offset`.
- [ ] 1 fonction = 1 tâche (ajouter N espaces, ajouter une chaîne, construire une ligne)
- [ ] Remplacer les globales `sentence` et `number_of_sentences` par des valeurs de retour

## v2 — textes longs (plusieurs lignes)
- [ ] Faire avancer `src` à chaque tour (sinon chaque ligne recopie le début)
- [ ] Sortir `size -= margin` de la boucle (sinon `size` diminue à chaque tour)
- [ ] Revoir la condition du `while` (`copied_char`)
- [ ] Revoir la taille du `malloc` (la place réelle pour le texte est 22, pas 24)
- [ ] Ligne 106, cas `size + 1` : si `src` est plus long que `size`, `strncpy` copie-t-il un `'\0'` ?
- [ ] Plus tard : couper aux espaces, pas au milieu d'un mot
