# Comment les passants réagissent-ils ?

## Sources et limites

Enquête du 26 décembre 2026. Le réseau de travail a refusé la consultation directe de Rockstar, Take-Two et du moteur de recherche. Aucun test personnel de GTA VI ni accès à son code. Les sources accessibles donnent des pistes de conception. Elles ne permettent pas de certifier la logique interne, la version du jeu, la fréquence d’une réaction ou sa disponibilité pour tous les passants.

* [Leonida Field Guide, fiche 4](https://github.com/wirsteve/Leonida-field-guide/blob/59fec89b50ca1a3672ae7445f7285b0a6fba1e50/docs/research/restricted/VIRAL_STUNTS.md) et [seconde série, fiche 8](https://github.com/wirsteve/Leonida-field-guide/blob/59fec89b50ca1a3672ae7445f7285b0a6fba1e50/docs/research/restricted/VIRAL_STUNTS_2.md). Ce guide de fans renvoie à [Game Rant](https://gamerant.com/gta-6-how-honk-flip-people-off/) et à [PC Gamer](https://www.pcgamer.com/games/grand-theft-auto/15-hidden-gta-6-controls-and-features-you-should-know-about/). Seul le guide a été lu directement. Ses deux fiches partagent une source.
* [Corpus public d’avis](https://github.com/Mbakhila/gta6-reviews-analysis/blob/06f055d5611e9bba29f1b8d08844e319f0830ba3/data/reviews.csv) de Mbakhila. Le CSV contient 61 500 lignes de données datées du 19 au 29 novembre 2026. Filtrage automatique puis lecture sélective. Après mise en minuscules, découpage sur point, !, ? et saut de ligne, normalisation des espaces et dédoublonnage, 4 177 fragments contiennent un des mots npc(s), pedestrian(s), civilian(s), passersby, pnj(s), peatones. Parmi eux, 12 contiennent greet, antagoniz ou taunt, 9 contiennent call (the) police/cops, film you, record you ou pull out…phone, 3 contiennent limp, bleed, crawl, wounded, injured ou injuries. Ce sont des occurrences textuelles, parfois hors sujet. Des recherches supplémentaires en français, espagnol et portugais ont aussi été faites. Authenticité des récits, indépendance des auteurs et durée de jeu invérifiables. Certains récits se contredisent ou semblent humoristiques.

## Ce qu’on peut en tirer

| Situation | Témoignages sur GTA VI | Choix pour Frontier Reactions dans RDR2 |
|---|---|---|
| Saluer, provoquer, calmer | Plusieurs avis parlent d’échanges contextualisés. D’autres décrivent des réponses répétitives ou une hostilité même après une salutation. | Conserver voix et répliques du jeu. Un salut réduit la méfiance, une désescalade réussie la réduit davantage. |
| Insister, insulter | Le guide décrit des conducteurs qui répondent, ignorent ou descendent se battre après des provocations. À pied, un geste hostile peut susciter une agression. | Mémoire individuelle, tolérance variable, puis prise de distance. Le jeu reste maître des bagarres. Aucune extrapolation des commandes automobiles aux chevaux. |
| Fixer, bloquer, bousculer | Quelques avis décrivent une irritation de proximité. Les récits divergent sur les collisions, en particulier dans les lieux bondés. | Distinguer une proximité passagère d’une intrusion soutenue et compter les bousculades signalées par le moteur. |
| Suivre un passant | Des auteurs rapportent avoir suivi des passants et observé leurs routines. Aucune séquence fiable ne décrit le moment où la cible se retourne ou fuit. | Détection originale par déplacement parallèle derrière une cible visible. La durée varie selon le tempérament. |
| Braquer | Des avis évoquent braquage, résistance, panique et alerte lors de la sortie d’une arme. Une arme visible et une menace ciblée ne sont pas distinguées de manière fiable. | Dans le contexte du western, porter une arme est courant. Réagir à la visée libre soutenue, sans forcer une reddition pendant un vol. |
| Tir raté, tir reçu | Des récits mentionnent fuite, abri ou immobilité. Très peu décrivent la réaction physique du blessé. Aucun modèle de blessure par membre vérifiable. | Séparer bruit, quasi-impact et blessure grâce aux événements de RDR2. Un survivant mobile peut fuir. Laisser au moteur la chute, les blessures graves, le sang et la mort. |
| Témoins | Des avis décrivent des appels à la police, des téléphones sortis pour filmer et des interventions. Les circonstances précises restent incertaines. | Réaction au bruit même hors du champ de vision proche, observation à distance si la vue est dégagée. Les signalements restent ceux de RDR2. |
| Mémoire, routines | Certains auteurs évoquent une reconnaissance ultérieure ou une reprise des activités. Aucune durée vérifiable. | Mémoire courte tant que le passant est suivi par le mod. Ne pas réécrire les emplois du temps, les factions ou les sauvegardes. |

Les délais et distances du mod sont des hypothèses de réglage. Pour vérifier une future vidéo, relever la version du jeu, le lieu, l’arme, les actions précédentes, la ligne de vue, la distance et la chronologie. Refaire le trajet avec des inconnus différents, sans mission ni recherche policière, puis comparer avec un passage témoin sans interaction.

## Références techniques RDR2

* [Natives et signatures](https://github.com/alloc8or/rdr3-nativedb-data/blob/df1faf3c35d7f3104cf86175cdbb8a92fa1643ab/natives.json) et [indices des interactions](https://github.com/Halen84/RDR3-Native-Flags-And-Enums/tree/1049e650690e3eff085988285df310a71af587f3/0x947E43F544B6AB34). Les noms et les paramètres résultent de travaux communautaires et doivent être validés en jeu.
* [Catalogue de modèles](https://github.com/slipzdev/ScriptHookRDR2DotNet/blob/0c607f51f31d14786c4d6cdaa54f3dde59e2bdb6/source/scripting_v3/RDR2/Entities/Peds/PedHash.cs). Seuls des modèles d’habitants ordinaires sont sélectionnés.
* [Script Hook RDR2 d’Alexander Blade](https://www.dev-c.com/rdr2/scripthookrdr2/). Interface contrôlée sur les déclarations et symboles d’import du SDK 1.0.1207.73 consultés via un miroir GitHub. Ce numéro identifie le SDK consulté, pas la version du runtime à installer.

## Ajouts de la version 0.2

Les réactions localisées et les échanges sont des choix de conception pour RDR2. Les données consultées pour cette version sont le [catalogue des os](https://github.com/femga/rdr3_discoveries/blob/master/boneNames/player_zero__boneNames.lua), les [paramètres vocaux](https://github.com/femga/rdr3_discoveries/tree/master/audio/audio_banks) et les [noms de contextes audio](https://github.com/femga/rdr3_discoveries/blob/master/audio/audio_banks/audio_banks.lua). Les identifiants de squelette relevés sur le modèle de référence peuvent varier selon les modèles de passants. Les noms de contextes sont utilisés pour appeler les ressources du jeu installé. Aucun enregistrement n’est fourni.

Dans les 68 banques examinées dont le nom contient TOWNFOLK, les salutations générales et les questions sur les nouvelles locales sont courantes. Seules sept comportaient le contexte SERIOUSLY_WOUNDED_HELP. Le mod peut demander PANIC_HELP, puis PLAY_PAIN si la demande de réplique échoue. Il ne garantit pas que le moteur joue le son.
