# Frontier Reactions — Orange 0.3

[Télécharger le ZIP pour RDR2 sur PC](https://github.com/IXSKY6000/rdr2-mod-gta6-npc/raw/refs/heads/main/downloads/FrontierReactions-Orange-0.3.zip)

Plugin ASI expérimental pour le **mode Histoire hors ligne, Windows x64**. Orange affiche ce que le mod détecte et demande au jeu. Les PNJ peuvent se parler, réagir à tes gestes et manifester leur douleur avec les voix de RDR2.

## Mise à jour depuis la 0.2

Ferme le jeu. Sauvegarde tes réglages personnalisés, puis remplace **FrontierReactions.asi** et **FrontierReactions.ini** à côté de **RDR2.exe**. Garde ton chargeur ASI et ton Script Hook fonctionnels. Les réglages de la 0.2 conserveraient notamment l’ancien délai entre les conversations.

## Première installation

1. Ferme RDR2. Conserve une sauvegarde manuelle séparée pour tes essais.
2. Télécharge [Script Hook RDR2 d’Alexander Blade](https://www.dev-c.com/rdr2/scripthookrdr2/) compatible avec ta version du jeu. Copie `ScriptHookRDR2.dll` à côté de `RDR2.exe`.
3. Il faut **un seul chargeur ASI**. Sur une installation vierge, utilise `dinput8.dll` du dossier `bin` du paquet si fourni. Si un chargeur est déjà installé, par exemple `version.dll` ou `dinput8.dll`, garde celui qui fonctionne. N’installe pas deux hooks en parallèle.
4. Extrais les deux fichiers ASI et INI indiqués plus haut dans le dossier du jeu. Ne change pas leurs noms. Aucun trainer, .NET ou Lenny’s Mod Loader n’est requis par Frontier Reactions.
5. Lance le mode Histoire et rejoins Valentine ou Saint Denis en exploration libre.

**Avant Red Dead Online**, restaure une installation sans mod, sans hook et sans chargeur. Les contrôles de session du script ne déchargent pas les DLL. Pour désinstaller uniquement Frontier Reactions, jeu fermé, retire ses fichiers ASI, INI et LOG.

## Lire le panneau

En haut à gauche, tu dois voir **Frontier Reactions / Orange 0.3**, l’état du mod et le nombre de PNJ suivis dans un rayon de 50 m. Le panneau peut indiquer une pause en mission. Il disparaît dans les menus, pendant les transitions, en caméra cinématique ou quand le personnage n’est pas contrôlable.

| Message possible | Ce que ça signifie |
|---|---|
| Tir détecté | Le jeu signale que le joueur a tiré. |
| Aucun impact confirmé sur un PNJ | Le mod n’a trouvé aucune cible touchée dans les données disponibles. |
| Tir détecté dans la jambe gauche | Le tir est associé à ce passant et le jeu a fourni un os de la jambe gauche. |
| PNJ touché, zone inconnue | La zone manque ou le mod ne reconnaît pas l’os. Aucune chute spécifique à la jambe n’est imposée. |
| Chute demandée au jeu | La demande a été acceptée. Son effet reste à vérifier. |
| Chute détectée par le jeu | Lors d’un contrôle suivant, le jeu a signalé un corps en chute physique ou une animation de souffrance au sol. La durée au sol peut varier. |
| Chute refusée / non confirmée | La commande a échoué ou aucun changement d’état n’a été observé dans la seconde suivante. |
| Deux passants discutent / Un passant répond | Le jeu a accepté une demande de réplique. Le volume et l’audibilité dépendent du moteur audio. |

Le dernier impact dispose de deux lignes réservées pendant 7 secondes. Trois autres lignes montrent les événements récents pendant environ 5 secondes. Plusieurs passants peuvent réagir au même tir.

**Aucun panneau en exploration libre ?** Vérifie `ShowHUD=1`, puis regarde la date et la première ligne de `FrontierReactions.log` à côté de l’ASI. Le plugin essaie d’y écrire `Frontier Reactions Orange 0.3 loaded` à chaque démarrage, même avec `Debug=0`. Si le fichier est absent ou ancien, contrôle le chemin des fichiers, les droits d’écriture et le journal du chargeur ASI. Si le message est bien présent, le script a démarré. Essaie `Debug=1` puis relance le jeu pour suivre les événements sans dépendre de l’affichage.

## PNJ et conversations

* Les interactions sociales couvrent 131 modèles de passants, contre 55 auparavant. Les PNJ assis ou en groupe peuvent aussi échanger quelques mots s’ils sont disponibles. Les membres du groupe du joueur restent exclus.
* En exploration libre, deux passants à moins de 4,5 m l’un de l’autre, à moins de 20 m de toi et sans obstacle entre eux peuvent échanger deux ou trois répliques. Ils se regardent et attendent leur tour. Le choix dépend notamment de l’heure et de la pluie. Les répliques proviennent des banques du jeu et peuvent parfois mal s’enchaîner.
* Une conversation peut commencer toutes les 6 secondes au minimum. Un même passant attend normalement 16 à 19 secondes avant d’en entamer une autre. Le mod suspend les discussions en cas de menace ou de tir. Si les participants s’éloignent, la réponse est annulée.
* Saluer, insulter, bousculer ou désamorcer une dispute modifie la tension individuelle. Marcher derrière un piéton qui avance dans la même direction à 1,5–7 m peut déclencher un regard puis une prise de distance. Le délai dépend du tempérament. Une visée libre prolongée peut provoquer une reddition ou une fuite.

## Blessures et compatibilité

Orange observe les événements de dégâts et les tirs à chaque image active. Toutes les 200 ms, il vérifie les passants alentour, les interactions signalées par le moteur et, en secours, une baisse de santé après un tir récent attribuable au joueur. Les tirs rapprochés peuvent être regroupés. Si un autre mod efface les données d’impact, la zone peut rester inconnue.

La détection des blessures s’étend aux humains adultes hors de la liste sociale. Les entités de mission, les cavaliers, les occupants de véhicules et le groupe du joueur sont exclus des réactions ajoutées. Un survivant touché à la jambe ou au pied peut tomber pendant 15 secondes. Les blessures au bras et au torse ont des durées de réaction vocale différentes. Une agonie déjà jouée par RDR2 est préservée. Le mod ne modifie ni la santé ni la durée de survie.

**[Ped Damage Overhaul de HJHughJanus](https://www.nexusmods.com/reddeadredemption2/mods/184)** est facultatif. Installe-le séparément selon les consignes de son auteur. Son code et son binaire ne sont pas inclus. Au démarrage, Orange recherche les modules chargés `PedDamageOverhaul.asi` et `PDO.asi`. Lorsque le panneau affiche **PDO détecté**, Orange laisse au mod externe les chutes et les sons de blessure. Il évite aussi de forcer la fuite du blessé pendant 15 secondes après un impact détecté. Les conversations restent disponibles. Si ton exemplaire utilise un autre nom ou se charge plus tard, règle `DamageMode=2` et relance. Le message **Dégâts externes** indique le réglage manuel, sans confirmer la présence du mod tiers. La cohabitation des deux plugins doit encore être testée en jeu.

## Réglages

Modifie le fichier INI puis relance le jeu. Les valeurs hors plage reprennent la valeur par défaut.

| Clé | Défaut | Effet |
|---|---:|---|
| Enabled | 1 | 0 désactive les réactions et laisse le panneau d’état |
| ShowHUD | 1 | 0 masque le panneau |
| DamageMode | 0 | 0 détecte PDO au démarrage, 1 force les blessures internes, 2 les confie à un autre mod |
| FollowMs | 6000 | Base de filature en ms, 3000 à 20000, modulée de ±25 % |
| PersonalSpaceMs | 3500 | Proximité à moins de 1,2 m hors conversation, 2000 à 15000 ms |
| ShotRadius | 30 | Portée du bruit simulé en mètres, 10 à 50. Ne limite pas la détection des impacts directs. |
| HandsUp | 1 | 0 privilégie la fuite sous la menace |
| LegDownMs | 15000 | Durée de chute demandée en ms, 0 à 60000. 0 désactive la chute ajoutée. |
| PainVoices | 1 | 0 coupe les sons de douleur demandés par ce mod |
| Reactions | 1 | 0 coupe les répliques contextuelles supplémentaires |
| Conversations | 1 | 0 désactive les échanges supplémentaires entre passants |
| ChatIntervalMs | 6000 | Délai minimal entre deux débuts d’échange, 4000 à 60000 ms |
| Debug | 0 | 1 ajoute les événements au journal du plugin |

## Compilation et validation

Depuis la racine des sources sous Linux avec GCC, Zig 0.14.1, GNU binutils, zip et unzip dans le PATH, exécute les commandes suivantes.

```sh
tools/test.sh
tools/build.sh
tools/package.sh
```

La variable ZIG accepte un chemin vers le binaire Zig. La bibliothèque d’import est construite à partir de sept noms de l’interface de Script Hook. Le SDK et le runtime tiers ne sont pas redistribués. Résultat dans `build/FrontierReactions.asi`.

Les tests simulent les appels natifs, les positions et les événements. L’ASI compilé a aussi été chargé sous Wine avec un simulateur de Script Hook. **Aucun lancement dans RDR2 sur Windows.** L’affichage réel, le son, les chutes et les interactions avec d’autres mods restent à vérifier.

Chaque version reçoit un nom de fruit, avec un numéro pour faciliter le diagnostic. Orange correspond à la 0.3. [Recherche et références techniques](docs/recherche.md).
