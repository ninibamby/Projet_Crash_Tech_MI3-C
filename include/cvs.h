#ifndef CVS_H
#define CVS_H


#include<stdio.h>
#include<stdlib.h>
#include <string.h>


// Définition des couleurs

#define RESET   "\033[0m"
#define ROUGE   "\033[31m"
#define VERT    "\033[32m"
#define JAUNE   "\033[33m"
#define BLEU    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BLANC   "\033[37m"



typedef struct {
    int year;
    char collision_id[20];
    char vehicle_id[20];
    int location;
    int user_type;
    int severity;
    int gender;
    int birth_year;
    int purpose;
} CsvData;



CsvData *recup_data(FILE *f);

int openf(char* nom, FILE** f);

void close_csv(FILE *f);

void viderBuffer();


#endif