// CMakeProject1.c : Defines the entry point for the application.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "Restaurace.h"

#define VSTUP_LEN 32
#define VYZVA_LEN 128
#define KLAVESA_KONEC 'q'
#define NAZEV_APLIKACE "Restauracni system"
#define POCET(pole) ((int)(sizeof (pole) / sizeof *(pole)))

typedef struct
{
	char klavesa;
	const char* popis;
	void (*akce)(void);

} PolozkaMenu;

Restaurace* prvni = NULL;

static int NactiRadek(char* buf, int size)
{
	if (!fgets(buf, size, stdin)) return 0;

	size_t len = strcspn(buf, "\n");
	if (buf[len] == '\n') {
		buf[len] = '\0';
	}
	else {
		int c;
		while ((c = getchar()) != '\n' && c != EOF);
	}
	return 1;
}

static int Zeptej_se(const char* vyzva, char* buf, int size)
{
	printf("%s", vyzva);
	return NactiRadek(buf, size);
}

static int Uprav_pole(const char* popis, const char* puvodni, char* buf, int size)
{
	char vyzva[VYZVA_LEN];
	snprintf(vyzva, sizeof vyzva, "%s [%s] : ", popis, puvodni);
	return Zeptej_se(vyzva, buf, size);
}

static void Pauza(void)
{
	char tmp[VSTUP_LEN];
	Zeptej_se("\nStisknete Enter pro pokracovani...", tmp, sizeof tmp);
}

static int Parse(char* text, double min, double max, double* out)
{
	for (char* c = text; *c; c++) {
		if (*c == ',') *c = '.';
	}

	char* end;
	*out = strtod(text, &end);
	if (end == text) return 0;
	while (isspace((unsigned char)*end)) end++;
	return !*end && *out >= min && *out <= max;
}

static int NactiCislo(const char* vyzva, double min, double max, double* out)
{
	char buf[VSTUP_LEN];
	return Zeptej_se(vyzva, buf, sizeof buf) && Parse(buf, min, max, out);
}

static int NactiCele(const char* vyzva, int min, int max, int* out)
{
	double v;
	if (!NactiCislo(vyzva, min, max, &v) || v != (int)v) return 0;

	*out = (int)v;
	return 1;
}

static void ChybaHodnoceni(void)
{
	printf("\nNeplatne hodnoceni, musi byt cislo od 0 do %.0f.\n", MAX_BODY);
}

static Restaurace* VyberRestauraci(const char* vyzva, int* index)
{
	int n = Pocet_restaurace(prvni);
	char text[VYZVA_LEN];

	*index = 0;
	if (!n) {
		printf("\nZadne restaurace.\n");
		return NULL;
	}

	printf("\n");
	Zobrazit_restaurace(prvni);
	snprintf(text, sizeof text, "\n%s (1-%d, 0 = zrusit): ", vyzva, n);

	if (!NactiCele(text, 0, n, index)) printf("\nNeplatne cislo.\n");
	else if (!*index) printf("\nZruseno.\n");
	return Najit_podle_indexu(prvni, *index);
}

static void OnAdd(void)
{
	char my_name[MAX_NAME_LEN], my_location[MAX_NAME_LEN], my_number[MAX_NAME_LEN];

	// dotazeme se na polozky
	if (!Zeptej_se("\nJmeno restaurace : ", my_name, sizeof my_name)) return;
	if (!Zeptej_se("\nUmisteni restaurace : ", my_location, sizeof my_location)) return;
	if (!Zeptej_se("\nTel. cislo restaurace : ", my_number, sizeof my_number)) return;

	// volame pridavaci funkci
	Pridat_restaurace(my_name, my_location, my_number, &prvni);
	printf("\nRestaurace pridana.\n");
}

static void OnEdit(void)
{
	int index;
	Restaurace* r = VyberRestauraci("Cislo restaurace k editaci", &index);
	if (!r) return;

	char my_name[MAX_NAME_LEN], my_location[MAX_NAME_LEN], my_number[MAX_NAME_LEN];

	printf("\n(Enter = ponechat puvodni hodnotu)\n\n");
	if (!Uprav_pole("Jmeno", r->name, my_name, sizeof my_name)) return;
	if (!Uprav_pole("Umisteni", r->location, my_location, sizeof my_location)) return;
	if (!Uprav_pole("Tel. cislo", r->number, my_number, sizeof my_number)) return;

	Upravit_restaurace(r, my_name, my_location, my_number);
	printf("\nRestaurace upravena.\n");
}

static void OnDelete(void)
{
	int index;
	Restaurace* r = VyberRestauraci("Cislo restaurace ke smazani", &index);
	if (!r) return;

	char jmeno[MAX_NAME_LEN];
	snprintf(jmeno, sizeof jmeno, "%s", r->name);

	if (del(index, &prvni)) printf("\nRestaurace '%s' smazana.\n", jmeno);
}

static void OnRate(void)
{
	int index;
	Restaurace* r = VyberRestauraci("Cislo restaurace k ohodnoceni", &index);
	if (!r) return;

	char vyzva[VYZVA_LEN], komentar[MAX_COMMENT_LEN];
	double body;

	snprintf(vyzva, sizeof vyzva, "\nHodnoceni 0-%.0f (muze byt desetinne, napr. 7,4): ", MAX_BODY);
	if (!NactiCislo(vyzva, 0, MAX_BODY, &body)) {
		ChybaHodnoceni();
		return;
	}
	if (!Zeptej_se("Slovni komentar (Enter = bez komentare): ", komentar, sizeof komentar)) return;

	if (!Pridat_Hodnoceni(r, (float)body, komentar)) {
		printf("\nHodnoceni se nepodarilo ulozit.\n");
		return;
	}
	printf("\nHodnoceni ulozeno. Nyni ma '%s' prumer %.1f/%.0f (%dx).\n",
		r->name, Avr_Hodnoceni(r), MAX_BODY, r->rating_count);
}

static void OnDetail(void)
{
	int index;
	Restaurace* r = VyberRestauraci("Cislo restaurace pro detail", &index);

	if (r) {
		printf("\n");
		Zobrazit_detail(r, index);
	}
}

static void OnShow(void)
{
	printf("\n");
	Zobrazit_restaurace(prvni);
}

static void OnSearch(void)
{
	char text[MAX_NAME_LEN], vstup[VSTUP_LEN];
	double min = 0;

	if (!Zeptej_se("\nHledany text v nazvu/umisteni (Enter = vse) : ", text, sizeof text)) return;
	if (!Zeptej_se("Minimalni prumer, napr. 7,5 (Enter = bez omezeni) : ", vstup, sizeof vstup)) return;
	if (vstup[0] && !Parse(vstup, 0, MAX_BODY, &min)) {
		ChybaHodnoceni();
		return;
	}

	printf("\n");
	int nalezeno = Hledat(prvni, text, (float)min);

	if (nalezeno) printf("\nNalezeno: %d (cisla v zavorkach jsou pozice v seznamu)\n", nalezeno);
	else printf("Nic nenalezeno.\n");
}

static void OnSort(void)
{
	int volba;

	if (!NactiCele("\nRadit podle (1 = hodnoceni, 2 = abecedy, 0 = zrusit): ", 0, 2, &volba) || !volba) {
		printf("\nZruseno.\n");
		return;
	}

	Seradit(&prvni, volba == 1);
	printf("\nSeznam serazen:\n\n");
	Zobrazit_restaurace(prvni);
}

static const PolozkaMenu menu[] = {
	{ 'p', "Pridat restauraci", OnAdd },
	{ 'e', "Editovat restauraci", OnEdit },
	{ 's', "Smazat restauraci", OnDelete },
	{ 'h', "Hodnoceni (body + komentar)", OnRate },
	{ 'd', "Detail restaurace (vsechna hodnoceni)", OnDetail },
	{ 'z', "Zobrazit vsechny", OnShow },
	{ 'n', "Najit (text / minimalni hodnoceni)", OnSearch },
	{ 'r', "Radit (podle hodnoceni / abecedne)", OnSort },
	{ KLAVESA_KONEC, "Konec", NULL }
};

static void VykresliMenu(void)
{
	int sirka = (int)strlen(NAZEV_APLIKACE);

	for (int i = 0; i < POCET(menu); i++) {
		if ((int)strlen(menu[i].popis) + 3 > sirka) sirka = (int)strlen(menu[i].popis) + 3;
	}
	sirka += 2;

	Vypis_caru(sirka);
	printf("| %-*s |\n", sirka - 2, NAZEV_APLIKACE);
	Vypis_caru(sirka);
	for (int i = 0; i < POCET(menu); i++) {
		printf("| %c: %-*s |\n", toupper((unsigned char)menu[i].klavesa), sirka - 5, menu[i].popis);
	}
	Vypis_caru(sirka);
	printf("\n");
}

int main()
{
	char line[VSTUP_LEN];
	char cmd = 0;

	do {
		system("cls");
		VykresliMenu();

		if (!NactiRadek(line, sizeof line)) break;
		cmd = (char)tolower((unsigned char)line[0]);

		for (int i = 0; i < POCET(menu); i++) {
			if (menu[i].klavesa == cmd && menu[i].akce) {
				menu[i].akce();
				Pauza();
			}
		}
	} while (cmd != KLAVESA_KONEC);

	Smazat_vse(&prvni);

	return 0;
}