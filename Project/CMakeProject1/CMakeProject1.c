// CMakeProject1.c : Defines the entry point for the application.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <windows.h>  // pro hvezdicky
#include "Header.h"

Restaurace Pridat_Restaurace(const char* name) {
	Restaurace r = {0}; 
	snprintf(r.name, sizeof r.name, "%s", name);   //v pripade: strncpy(r.name, name, MAX_NAME_LEN - 1); ale padding bude 0
	return r;
}

int Pridat_Hodnoceni(Restaurace* r, int rating) {
	if (r->rating_count >= MAX_RATINGS) {
		return 0;  // plny
	}
	r->ratings[r->rating_count++] = rating;
	return 1;      // dobry
}

float Avr_Hodnoceni(Restaurace* r) {
	float avr = 0;
	if (!r->rating_count) {
		return 0.0f;
	}
	for (int z = 0; z < r->rating_count;z++) {
		avr += r->ratings[z];
		if (z + 1 == r->rating_count) {
			avr = avr / r->rating_count;
		}
	}
	return avr;
}
/*
const char* Hvezdicky(float avg) {
	static const char* hvezdicky[] = {
		"☆☆☆☆☆",  // 0.0
		"⯪☆☆☆☆",  // 0.5
		"★☆☆☆☆",  // 1.0
		"★⯪☆☆☆",  // 1.5
		"★★☆☆☆",  // 2.0
		"★★⯪☆☆",  // 2.5
		"★★★☆☆",  // 3.0
		"★★★⯪☆",  // 3.5
		"★★★★☆",  // 4.0
		"★★★★⯪",  // 4.5
		"★★★★★"   // 5.0
	};

	int pulky = (int)(avg * 2 + 0.5f);  //    ★★⯪☆☆  ★ bere 3 bajty
	if (pulky < 0) pulky = 0;
	if (pulky > 10) pulky = 10;

	return hvezdicky[pulky];
}
*/

const char* Hvezdicky(float avg) {
	static const char* stars[] = {
			"-----", "*----", "**---", "***--", "****-", "*****"
	};
	int full = (int)(avg + 0.5f);
	if (full < 0) full = 0;
	if (full > 5) full = 5;
	return stars[full];
}


int main()
{
	SetConsoleOutputCP(CP_UTF8); // pro hvezdicky, compiluj do na exe a spuste v console na windows
	
	Restaurace test = Pridat_Restaurace("moje restaurace");
	Pridat_Hodnoceni(&test, 5);
	Pridat_Hodnoceni(&test, 2);
	Pridat_Hodnoceni(&test, 5);

	printf("%s\n", test.name);
	printf("%s\n", Hvezdicky(Avr_Hodnoceni(&test)));

	printf("%d\n\n", test.rating_count );

	printf("%.2f", Avr_Hodnoceni(&test));
	
	return 0;
}
