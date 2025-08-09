Gestion de Parking en C :

Description :

Ce projet implémente une gestion simple d’un parking en langage C, utilisant des structures de données classiques : pile pour le parking, file d’attente pour les voitures en attente, et liste circulaire pour les niveaux du parking.

Le programme permet d’ajouter et de retirer des voitures, d’afficher les voitures actuellement garées ainsi que celles en attente, et de visualiser les différents niveaux du parking.

⸻

Fonctionnalités :
	•	Ajouter une voiture : Ajoute une voiture dans le parking si une place est disponible, sinon elle est mise en file d’attente.
	•	Retirer une voiture : Retire la dernière voiture entrée (pile) et, si possible, fait entrer la première voiture de la file d’attente.
	•	Afficher voitures dans le parking : Liste toutes les voitures garées.
	•	Afficher la file d’attente : Montre les voitures en attente d’une place.
	•	Afficher les niveaux : Affiche les niveaux du parking sous forme de liste circulaire.

⸻

Structure du projet :
	•	Voiture : structure contenant immatriculation, modèle, et heure d’entrée.
	•	Pile : structure représentant le parking (LIFO).
	•	File : structure représentant la file d’attente (FIFO).
	•	Liste circulaire : pour gérer les niveaux du parking.
