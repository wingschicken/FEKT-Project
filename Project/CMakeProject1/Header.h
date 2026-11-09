#pragma once

#define MAX_NAME_LEN 50
#define MAX_RATINGS 20

typedef struct
{
	char name[MAX_NAME_LEN];
	int ratings[MAX_RATINGS];
	int rating_count;

} Restaurace;