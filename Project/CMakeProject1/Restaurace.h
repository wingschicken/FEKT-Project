#pragma once

#define MAX_NAME_LEN 50
#define MAX_COMMENT_LEN 200
#define MAX_BODY 10.0f
#define POCET_HVEZD 5

typedef struct Hodnoceni
{
	float body;
	char komentar[MAX_COMMENT_LEN];
	struct Hodnoceni* dalsi;

} Hodnoceni;

typedef struct Restaurace
{
	char name[MAX_NAME_LEN];
	char location[MAX_NAME_LEN];
	char number[MAX_NAME_LEN];
	Hodnoceni* hodnoceni;
	float rating_sum;
	int rating_count;
	struct Restaurace* dalsi;

} Restaurace;

void Pridat_restaurace(const char* name, const char* location, const char* number, Restaurace** uk_prvni);
void Upravit_restaurace(Restaurace* r, const char* name, const char* location, const char* number);
int del(int index, Restaurace** uk_prvni);
void Smazat_vse(Restaurace** uk_prvni);

int Pocet_restaurace(const Restaurace* prvni);
Restaurace* Najit_podle_indexu(Restaurace* prvni, int index);

int Pridat_Hodnoceni(Restaurace* r, float body, const char* komentar);
float Avr_Hodnoceni(const Restaurace* r);

void Zobrazit_restaurace(const Restaurace* prvni);
void Zobrazit_detail(const Restaurace* r, int index);
void Vypis_caru(int sirka);

int Hledat(const Restaurace* prvni, const char* text, float min_prumer);
void Seradit(Restaurace** uk_prvni, int podle_hodnoceni);