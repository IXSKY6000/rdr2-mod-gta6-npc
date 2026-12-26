# Frontier Reactions 0.2 — RDR2 PC

Plugin ASI expérimental pour le **mode Histoire hors ligne sur Windows x64**. Il ajoute des réactions aux passants de 55 modèles de ville et de travailleurs. [Recherche et choix de conception](docs/recherche.md).

[Télécharger Frontier Reactions 0.2 pour Windows x64](https://github.com/IXSKY6000/rdr2-mod-gta6-npc/raw/refs/heads/main/downloads/FrontierReactions-0.2.zip)

## Nouveautés de la 0.2

* **Jambe ou pied.** Quand le moteur signale un tir du joueur et identifie un os de la jambe, le mod demande une chute physique de 15 secondes sur un survivant éligible. La récupération reste possible. Si RDR2 a déjà lancé une animation de souffrance au sol, le mod la préserve.
* **Bras et torse.** Un survivant mobile peut tenter de fuir. Les réactions vocales sont possibles pendant 4,5 secondes pour le bras, 10 secondes pour le torse et 6,5 secondes pour une zone non reconnue. Le mod ne modifie ni les points de vie ni la durée de survie. Des tirs rapprochés peuvent être regroupés par le moteur.
* **Blessés au sol.** Le mod peut demander un gémissement, un cri ou un appel à l’aide, y compris pendant une agonie détectée par le jeu. Les demandes sont espacées de 3,4 à 5,2 secondes par personnage. Les voix disponibles varient selon les PNJ.
* **Réactions vocales.** Un passant peut commenter une bousculade, une insulte, une filature ou une menace. Seules les banques vocales déjà présentes dans le jeu sont utilisées.
* **Échanges entre passants.** Deux habitants disponibles à moins de 4 m l’un de l’autre et à moins de 15 m du joueur peuvent se saluer ou échanger une question et une réponse. Le second attend que le premier ait terminé. Le mod annule la réponse si le duo se sépare ou si un danger est détecté. Le choix de clips génériques peut parfois donner une réponse décalée.

## Installation

Pour mettre à jour la version 0.1, ferme le jeu, conserve une copie de ton INI personnalisé, puis remplace les fichiers ASI et INI par ceux de la version 0.2.

1. Ferme RDR2. Fais une sauvegarde manuelle séparée avant tes essais et conserve une copie de tes fichiers de mods actuels.
2. Télécharge [Script Hook RDR2 d’Alexander Blade](https://www.dev-c.com/rdr2/scripthookrdr2/) dans une version compatible avec ton exécutable. Vérifie la liste de versions prises en charge sur le site. Si ta version est absente, attends une mise à jour.
3. Copie `ScriptHookRDR2.dll` à côté de `RDR2.exe`. Il faut aussi **un seul chargeur ASI**. Sur une installation vierge, utilise `dinput8.dll` du dossier `bin` du paquet si fourni. Si un chargeur est déjà installé, par exemple `version.dll` ou `dinput8.dll`, garde celui qui fonctionne et ne les cumule pas. Aucun trainer requis.
4. Copie seulement `FrontierReactions.asi` et `FrontierReactions.ini` de notre ZIP dans ce même dossier. Laisse les noms inchangés. Le ZIP ne contient aucune DLL de tiers.
5. Lance le mode Histoire et rejoins Valentine ou Saint Denis en exploration libre. Le mod fonctionne automatiquement. Les commandes pour saluer, provoquer et désamorcer restent celles du jeu.

La cible est l’interface native de Blade. Le plugin n’utilise ni .NET, ni Lenny’s Mod Loader. La compatibilité avec un autre fournisseur comme ScriptHookRDR2 V2 et la stabilité relative des deux distributions restent à vérifier. N’installe pas deux hooks en parallèle.

**Avant Red Dead Online**, restaure une installation sans mod, sans hook et sans chargeur. Les contrôles de session du script ne déchargent pas les DLL. Pour désinstaller uniquement ce mod, jeu fermé, retire ses fichiers ASI, INI et éventuellement LOG.

## Ce que tu peux essayer

| Essai hors mission | Réaction demandée par le plugin |
|---|---|
| Saluer puis laisser de l’espace | Regard bref et baisse de la tension. Une désescalade reconnue par le moteur la remet à zéro. |
| Insulter plusieurs fois, gêner le passage ou bousculer | Les incidents s’accumulent. Un passant peut s’éloigner après sa réplique. Un témoin d’insulte peut regarder le joueur. |
| Marcher entre 1,5 et 7 m derrière le même piéton qui avance | Regard à mi-parcours puis éloignement après environ 4,5 à 7,5 s de filature continue. Tourner dans une autre rue ou s’arrêter réduit le compteur. |
| Rester à moins de 1,2 m hors conversation | Regard puis prise de distance. |
| Viser librement avec une arme à feu, sans déclencher un vol | Après environ 400 ms, certains lèvent les mains à moins de 12 m. D’autres fuient. Une visée maintenue peut déclencher une fuite après 3 s. |
| Tirer à proximité | Les témoins proches peuvent fuir même sans voir le tireur. Plus loin, une vue dégagée permet un regard ou une fuite. Un tir frôlant signalé par le moteur est prioritaire. |
| Toucher un passant hors jambe | Demande de fuite prolongée si le survivant peut encore se déplacer. Le script attend au maximum 2,4 s si le personnage est occupé, par exemple pendant une chute. Il laisse les blessures graves au jeu. |

Les trois tempéraments sont attribués à partir de l’identifiant et du modèle du passant. Les compteurs sont en mémoire uniquement. Le script échantillonne les PNJ toutes les 200 ms dans un rayon de 50 m et observe les tirs du joueur à chaque image active. Il ne crée ni réplique, ni animation, ni crime. Le moteur peut refuser ou interrompre une tâche et conserve ses dialogues, sa gestion des témoins, sa physique et ses combats.

Le plugin se suspend notamment en session réseau détectée, en pause, en mission signalée ou si le contrôle du joueur est retiré. Il ignore les modèles hors liste, les entités de mission, les groupes détectés, les cavaliers, les occupants de véhicules et de nombreuses activités en cours. Ces filtres peuvent aussi écarter un passant ordinaire. Le jeu et les autres mods peuvent modifier ces états. Évite les autres mods de comportement pendant le premier essai.

## Réglages et diagnostic

Modifie le fichier INI puis relance le jeu. Les valeurs hors plage reprennent la valeur par défaut.

| Clé | Défaut | Effet |
|---|---:|---|
| Enabled | 1 | 0 désactive les réactions du plugin |
| FollowMs | 6000 | Base de filature en ms, 3000 à 20000, modulée de ±25 % |
| PersonalSpaceMs | 3500 | Proximité continue en ms, 2000 à 15000 |
| ShotRadius | 30 | Portée maximale du bruit simulé en mètres, 10 à 50. Ne limite pas les événements directs de tir. |
| HandsUp | 1 | 0 privilégie la fuite sous la menace |
| LegDownMs | 15000 | Durée de chute demandée en ms, 0 à 60000. 0 désactive la chute ajoutée. |
| PainVoices | 1 | 0 coupe les sons de douleur demandés par le mod |
| Reactions | 1 | 0 coupe les répliques contextuelles ajoutées par le mod |
| Conversations | 1 | 0 désactive les échanges supplémentaires entre passants |
| ChatIntervalMs | 12000 | Intervalle minimal en ms entre deux débuts d’échange, 5000 à 60000. Un même passant attend au moins 25 s. |
| Debug | 0 | 1 écrit les demandes dans FrontierReactions.log à côté de l’ASI, si le dossier est accessible en écriture |

Pour le premier essai, mets `Debug=1`. Vérifie la ligne `Frontier Reactions 0.2 loaded`, puis cherche `look` et `back-off` après une filature. Essaie plusieurs passants en marche, hors groupe et sans activité particulière. Compare le même trajet avec `Enabled=0`. Le journal est recréé au chargement actif en mode diagnostic. Il indique les commandes demandées, sans confirmer leur exécution visuelle. Si le jeu refuse de démarrer, retire d’abord les deux fichiers du mod et vérifie la compatibilité du hook avec ta version du jeu.

Au calme dans une rue de Valentine, attends un échange et vérifie les entrées `chat-start` et `chat-reply`. Une réaction à une blessure peut produire `leg-down`, `pain` ou `wounded-speech`. Une prise de parole contextuelle produit `reaction-speech`. Les demandes de chute et de lecture audio peuvent échouer selon la situation et les ressources du personnage.

## Compilation et validation

Depuis la racine des sources sous Linux, avec GCC, Zig 0.14.1 et les outils GNU binutils et zip disponibles dans le PATH, exécute les commandes suivantes.

```sh
tools/test.sh
tools/build.sh
tools/package.sh
```

La variable ZIG accepte aussi un chemin vers le binaire Zig. Le script construit la bibliothèque d’import à partir de sept noms publics de l’interface du hook. Le SDK et le runtime tiers ne sont pas redistribués. Résultat dans `build/FrontierReactions.asi`.

Les tests couvrent les décisions et une simulation des appels natifs avec positions, événements et personnages fictifs. Vérifications réalisées sous Linux avec compilation croisée. **Aucun lancement dans RDR2 sur Windows**. Fluidité, délais réels, compatibilité avec les versions installées et rendu des réactions restent à valider en jeu.
