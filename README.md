# 🚗 Projet Crash Tech — MI3-C

Projet réalisé en langage C sous Linux.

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

```text
Projet_Crash_Tech_MI3-C
 ┣ main.c
 ┣ csv.c
 ┣ csv.h
 ┣ age_data.c
 ┣ age_data.h
 ┣ year_data.c
 ┣ year_data.h
 ┣ crash_data.c
 ┣ crash_data.h
 ┣ Makefile
 ┗ README.md
```

---

## Compilation utilisée

- GCC
- Linux
- Make

Options de compilation :

```bash
-Wall -Wextra -g
```

---

## Fonctionnalités

- Analyse des données issues d'un fichier CSV
- Statistiques par année
- Statistiques par âge
- Affichage des pyramides des âges
- Consultation des accidents
- Organisation des accidents avec des arbres AVL
- Recherche de véhicules et d'accidents
- Gestion dynamique des données
- Libération de la mémoire

---

## Membres du projet

- PAYET Nino
- GIL-THELIER Valentin
- BERTOULI Sifeddine
