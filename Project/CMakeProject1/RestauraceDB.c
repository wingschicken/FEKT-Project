#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "Restaurace.h"

#define PREFIX_LEN 6
#define MEZERA_SLOUPCU 3
#define TEXT_HODNOCENI_LEN 48

#define POPIS_JMENO "Jmeno:"
#define POPIS_UMISTENI "Umisteni:"
#define POPIS_TELEFON "Telefon:"
#define POPIS_HODNOCENI "Hodnoceni:"
#define TEXT_BEZ_HODNOCENI "bez hodnoceni"
#define TEXT_BEZ_KOMENTARE "(bez komentare)"

static int Porovnej_text(const char* a, const char* b)
{
	while (*a && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
		a++;
		b++;
	}
	return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static int Obsahuje(const char* hay, const char* needle)
{
	for (size_t n = strlen(needle); ; hay++) {
		size_t i = 0;
		while (i < n && tolower((unsigned char)hay[i]) == tolower((unsigned char)needle[i])) i++;
		if (i == n) return 1;
		if (!*hay) return 0;
	}
}

void Pridat_restaurace(const char* name, const char* location, const char* number, Restaurace** uk_prvni)
{
	Restaurace* r = calloc(1, sizeof * r);
	if (!r) return;

	Upravit_restaurace(r, name, location, number);

	Restaurace** p = uk_prvni;
	while (*p) p = &(*p)->dalsi;
	*p = r;
}

void Upravit_restaurace(Restaurace* r, const char* name, const char* location, const char* number)
{
	if (name[0]) snprintf(r->name, sizeof r->name, "%s", name);
	if (location[0]) snprintf(r->location, sizeof r->location, "%s", location);
	if (number[0]) snprintf(r->number, sizeof r->number, "%s", number);
}

int Pocet_restaurace(const Restaurace* prvni)
{
	int n = 0;
	for (; prvni; prvni = prvni->dalsi) n++;
	return n;
}

Restaurace* Najit_podle_indexu(Restaurace* prvni, int index)
{
	for (int i = 1; prvni && i < index; i++) prvni = prvni->dalsi;
	return index < 1 ? NULL : prvni;
}

int del(int index, Restaurace** uk_prvni)
{
	Restaurace** p = uk_prvni;
	for (int i = 1; *p && i < index; i++) p = &(*p)->dalsi;
	if (index < 1 || !*p) return 0;

	Restaurace* smazat = *p;
	*p = smazat->dalsi;
	while (smazat->hodnoceni) {
		Hodnoceni* h = smazat->hodnoceni;
		smazat->hodnoceni = h->dalsi;
		free(h);
	}
	free(smazat);
	return 1;
}

void Smazat_vse(Restaurace** uk_prvni)
{
	while (del(1, uk_prvni));
}

int Pridat_Hodnoceni(Restaurace* r, float body, const char* komentar)
{
	Hodnoceni* h = (body < 0 || body > MAX_BODY) ? NULL : calloc(1, sizeof * h);
	if (!h) return 0;

	h->body = body;
	snprintf(h->komentar, sizeof h->komentar, "%s", komentar);

	Hodnoceni** p = &r->hodnoceni;
	while (*p) p = &(*p)->dalsi;
	*p = h;

	r->rating_sum += body;
	r->rating_count++;
	return 1;      // dobry
}

float Avr_Hodnoceni(const Restaurace* r)
{
	return r->rating_count ? r->rating_sum / r->rating_count : 0.0f;
}

static void Text_hodnoceni(const Restaurace* r, char* out, size_t size)
{
	if (!r->rating_count) {
		snprintf(out, size, "%s", TEXT_BEZ_HODNOCENI);
		return;
	}

	float avg = Avr_Hodnoceni(r);
	int full = (int)(avg / MAX_BODY * POCET_HVEZD + 0.5f);
	char hvezdy[POCET_HVEZD + 1];

	for (int i = 0; i < POCET_HVEZD; i++) hvezdy[i] = i < full ? '*' : '-';
	hvezdy[POCET_HVEZD] = '\0';
	snprintf(out, size, "%s %.1f/%.0f (%dx)", hvezdy, avg, MAX_BODY, r->rating_count);
}

static int Sloupec(const Restaurace* r)
{
	char hodnoceni[TEXT_HODNOCENI_LEN];
	const char* texty[] = { r->name, r->location, r->number, hodnoceni };
	int max = (int)strlen(POPIS_HODNOCENI);

	Text_hodnoceni(r, hodnoceni, sizeof hodnoceni);
	for (int i = 0; i < 4; i++) {
		if ((int)strlen(texty[i]) > max) max = (int)strlen(texty[i]);
	}
	return max;
}

void Vypis_caru(int sirka)
{
	putchar('|');
	while (sirka-- > 0) putchar('-');
	puts("|");
}

static void Vypis_kartu(const Restaurace* r, int index, int sloupec)
{
	char cislo[PREFIX_LEN + 1], hodnoceni[TEXT_HODNOCENI_LEN];
	snprintf(cislo, sizeof cislo, "[%d]", index);
	Text_hodnoceni(r, hodnoceni, sizeof hodnoceni);

	const char* radky[][3] = {
		{ cislo, POPIS_JMENO, POPIS_UMISTENI },
		{ "", r->name, r->location },
		{ "", POPIS_TELEFON, POPIS_HODNOCENI },
		{ "", r->number, hodnoceni }
	};
	int sirka = PREFIX_LEN + 2 * sloupec + MEZERA_SLOUPCU + 2;

	Vypis_caru(sirka);
	for (int i = 0; i < 4; i++) {
		printf("| %-*s%-*s%*s%-*s |\n", PREFIX_LEN, radky[i][0],
			sloupec, radky[i][1], MEZERA_SLOUPCU, "", sloupec, radky[i][2]);
	}
	Vypis_caru(sirka);
}

int Hledat(const Restaurace* prvni, const char* text, float min_prumer)
{
	int sloupec = 0, nalezeno = 0, i = 1;

	for (const Restaurace* p = prvni; p; p = p->dalsi) {
		if (Sloupec(p) > sloupec) sloupec = Sloupec(p);
	}
	for (const Restaurace* p = prvni; p; p = p->dalsi, i++) {
		if (!Obsahuje(p->name, text) && !Obsahuje(p->location, text)) continue;
		if (min_prumer > 0 && Avr_Hodnoceni(p) < min_prumer) continue;

		Vypis_kartu(p, i, sloupec);
		nalezeno++;
	}
	return nalezeno;
}

void Zobrazit_restaurace(const Restaurace* prvni)
{
	if (!Hledat(prvni, "", 0)) printf("Zadne restaurace.\n");
}

void Zobrazit_detail(const Restaurace* r, int index)
{
	Vypis_kartu(r, index, Sloupec(r));
	if (!r->hodnoceni) {
		printf("\nZatim zadna hodnoceni.\n");
		return;
	}

	printf("\nHodnoceni:\n");
	int i = 1;
	for (const Hodnoceni* h = r->hodnoceni; h; h = h->dalsi, i++) {
		printf("  %d. %.1f/%.0f - %s\n", i, h->body, MAX_BODY, h->komentar[0] ? h->komentar : TEXT_BEZ_KOMENTARE);
	}
}

static int Porovnej(const Restaurace* a, const Restaurace* b, int podle_hodnoceni)
{
	if (podle_hodnoceni && (a->rating_count || b->rating_count)) {
		if (!a->rating_count) return 1;
		if (!b->rating_count) return -1;
		if (Avr_Hodnoceni(a) != Avr_Hodnoceni(b)) return Avr_Hodnoceni(a) > Avr_Hodnoceni(b) ? -1 : 1;
	}
	return Porovnej_text(a->name, b->name);
}

void Seradit(Restaurace** uk_prvni, int podle_hodnoceni)
{
	Restaurace* serazene = NULL;
	Restaurace* p = *uk_prvni;

	while (p) {
		Restaurace* dalsi = p->dalsi;
		Restaurace** q = &serazene;

		while (*q && Porovnej(*q, p, podle_hodnoceni) <= 0) q = &(*q)->dalsi;
		p->dalsi = *q;
		*q = p;
		p = dalsi;
	}
	*uk_prvni = serazene;
}