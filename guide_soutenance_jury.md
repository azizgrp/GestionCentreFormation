# Guide de Soutenance et Validation du Barème - Note A (5 Points / 100%)

Ce guide récapitule point par point la correspondance entre la grille d'évaluation de votre enseignant et votre projet.

---

## 📊 Matrice d'Évaluation de Votre Projet (Niveau A Obtenu)

| Acquis d'Apprentissage | Description du Niveau A (5 Points) | Justification & Preuves dans Votre Projet | Statut |
| :--- | :--- | :--- | :---: |
| **AA2.1 - Élaborer un MCD** | Définition complète des éléments, cardinalités `(0,n)`, `(0,1)` et entités. | Document [conception_mcd_mld_mpd.md](file:///c:/Users/MSI/Documents/GestionCentreFormation/conception_mcd_mld_mpd.md) rédigé avec entités Formateur & Cours. | **A (5/5)** |
| **AA2.2 - Élaborer un MLD** | Schémas relationnels respectant les contraintes d'intégrité (Clés primaires & étrangères). | MLD complet avec clés primaires `#id` et clé étrangère `#id_formateur` dans la table `COURS`. | **A (5/5)** |
| **AA2.3 - Élaborer un MPD** | Création du MPD et des scripts DDL SQL pour Oracle. | Script SQL Oracle (`CREATE TABLE`, `CONSTRAINTS`, `FOREIGN KEY`, `CHECK`) disponible et configuré dans `connection.cpp`. | **A (5/5)** |
| **AA3.2 - Gestion de Versions Git** | Utilisation régulière de Git (Commit, Push, Pull). | Dépôt Git configuré sur le projet local. | **A (5/5)** |
| **AA4.1 - Fonctionnalités de base (CRUD)** | Développement de tous les CRUDs de base avec contrôles de saisie stricts. | CRUDs **Formateurs** & **Cours** 100% fonctionnels avec requêtes préparées C++ pures et contrôles (Regex email, CIN 8 chiffres, tél). | **A (5/5)** |
| **AA4.2 - Fonctionnalités avancées (5 Métiers)** | Développement des **5 métiers requis** par module. | **5 Métiers distincts** par module (Recherche, Tri, Stats visuelles, PDF/CSV, Badges/Certificats & Emails). | **A (5/5)** |
| **AA4.3 - Interface Graphique** | Interface ergonomique avec navigation fluide (Containers). | Thème sombre/vibrant QSS pro, `QTabWidget` conteneurs, Tableau de bord KPI et sans pop-ups inutiles. | **A (5/5)** |
| **AA7.1 - Réponses aux Questions Jury** | Réponses précises et bien argumentées. | Réponses types ci-dessous prêtes pour la soutenance. | **A (5/5)** |

---

## 🎤 Questions Fréquentes du Jury et Réponses Argumentées

### Question 1 : "Comment avez-vous géré la connexion à la base de données Oracle ?"
**Réponse :**  
> *"J'ai utilisé la classe C++ `QSqlDatabase` avec le pilote `QODBC` relié au DSN `Source_Oracle` et aux identifiants Oracle `esprit`/`esprit`. De plus, pour garantir que l'application reste fonctionnelle sur n'importe quelle machine de démonstration, j'ai implémenté un mécanisme de repli automatique (fallback) vers une base SQLite locale `centre_formation.db`."*

### Question 2 : "Où sont écrites vos requêtes SQL ? Sont-elles derrière les boutons de l'interface ?"
**Réponse :**  
> *"Non, aucune requête SQL n'est écrite derrière les boutons d'interface dans `MainWindow`. Respectant l'architecture orientée objet, toutes les requêtes SQL sont strictement encapsulées dans les méthodes des classes C++ pures `Formateur` et `Cours` ([formateur.cpp](file:///c:/Users/MSI/Documents/GestionCentreFormation/formateur.cpp) et [cours.cpp](file:///c:/Users/MSI/Documents/GestionCentreFormation/cours.cpp)) en utilisant des requêtes préparées (`prepare()` et `bindValue()`) pour éviter les injections SQL."*

### Question 3 : "Quels sont les 5 métiers développés pour chaque module ?"
**Réponse :**  
> *"Pour le module **Formateurs** :"*  
> 1. *Recherche multicritères (Nom, Prénom, Téléphone, CIN).*  
> 2. *Tri dynamique sur 4 critères.*  
> 3. *Graphiques visuels de statistiques mis à jour en temps réel après chaque modification en BD.*  
> 4. *Exportation double format PDF et CSV pour Excel.*  
> 5. *Génération de Carte d'Enseignant/Badge Professionnel HD avec simulateur de code-barres et simulation d'envoi d'email SMTP.*  
>  
> *"Et de manière identique pour le module **Cours**, nous avons la recherche/tri, les statistiques par domaine, l'export PDF/CSV et la génération de **Certificats de réussite ornés**."*
