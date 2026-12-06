#ifndef CALLBACK_H
#define CALLBACK_H

#include <stdio.h>
#include "sqlite3.h"
#include <string.h>
#include <stdlib.h>

static int callback(void* data, int argc, char** argv, char** azColName) {
	fprintf(stderr, "%s: ", (const char*)data);

	for (int i = 0; i < argc; i++) {
		printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
	}

	printf("\n");
	return 0;
}

#endif
