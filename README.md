# 🚗 Projet Crash Tech — MI3-C

Projet réalisé en langage C sous Linux.

## Présentation du projet

Crash Tech est un programme permettant d'analyser et de consulter des données d'accidents de la route à partir d'un fichier CSV.

Il propose trois modes d'utilisation permettant d'étudier les accidents selon différentes approches : par année, par âge ou par consultation détaillée des accidents.

Le projet utilise notamment des arbres AVL pour organiser et rechercher efficacement certaines données.

---

## Installation et lancement

### Cloner le projet depuis GitHub

```bash
git clone https://github.com/ninibamby/Projet_Crash_Tech_MI3-C.git
```

### Entrer dans le dossier du projet

```bash
cd Projet_Crash_Tech_MI3-C
```

### Compiler le projet

```bash
make
```

### Lancer les statistiques par année

```bash
./CrashTech YEAR_DATA data.csv
```

### Lancer les statistiques par âge

```bash
./CrashTech AGE_DATA data.csv
```

### Consulter les accidents

```bash
./CrashTech CRASH_DATA data.csv
```

### Nettoyer les fichiers compilés

Supprimer les fichiers objets :

```bash
make clean
```

Supprimer les fichiers objets et l'exécutable :

```bash
make mrproper
```

---

## Organisation du projet

### Fichiers sources (.c)

- `main.c` : point d'entrée du programme.
- `csv.c` : lecture et traitement des données CSV.
- `age_data.c` : traitement des statistiques par âge.
- `year_data.c` : traitement des statistiques par année.
- `crash_data.c` : consultation et gestion des accidents.

### Fichiers d'en-tête (.h)

- `csv.h`
- `age_data.h`
- `year_data.h`
- `crash_data.h`

### Autres fichiers

- `Makefile` : automatisation de la compilation.
- `README.md` : documentation du projet.

---

## Fonctionnalités

### 1. YEAR_DATA — Statistiques par année

- Analyse des accidents selon leur année.
- Organisation et exploitation des données annuelles.
- Affichage des statistiques correspondantes.

### 2. AGE_DATA — Statistiques par âge

- Analyse des accidents selon l'âge des personnes impliquées.
- Calcul et affichage des statistiques par tranche d'âge.
- Génération de pyramides des âges.

### 3. CRASH_DATA — Consultation des accidents

- Consultation des accidents enregistrés dans le fichier CSV.
- Organisation des accidents à l'aide d'arbres AVL.
- Recherche de véhicules et d'accidents.
- Gestion dynamique des données.
- Libération de la mémoire.

---

## Membres du projet

- PAYET Nino
- BERTOULI Sifeddine