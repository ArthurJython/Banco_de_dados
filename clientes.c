#include "callback.h"

#define size 256

void show(sqlite3* db, char* bank, int result) {
	char* error = NULL;
	result = sqlite3_open(bank, &db);
	const char* query = "SELECT * FROM PERSON;";
	sqlite3_exec(db, query, callback, "PERSON", NULL);
	if (result != SQLITE_OK)
		printf("Error: %s", error);
}

void create(char* bank_name, int result) {
	sqlite3* db;
	char* error = NULL;
	result = sqlite3_open(bank_name, &db);
	const char* default_sql =
		"CREATE TABLE IF NOT EXISTS PERSON("
		"ID INT PRIMARY KEY NOT NULL, "
		"NAME TEXT NOT NULL, "
		"SURNAME TEXT NOT NULL, "
		"AGE INT NOT NULL, "
		"ADDRESS CHAR(50), "
		"SALARY REAL);";
	result = sqlite3_exec(db, default_sql, NULL, 0, &error);
	if (result != SQLITE_OK)
		printf("Error: %s", error);
}

void add(char* argv[], char* bank, int result) {
	sqlite3* db;
	char* error = NULL;
	result = sqlite3_open(bank, &db);
	char buffer[120];
	int id = atoi(argv[3]);
	int age = atoi(argv[6]);
	float salary = atof(argv[8]);
	sprintf(buffer,
        "INSERT OR REPLACE INTO PERSON VALUES(%d, '%s', '%s', %d, '%s', %.2f);",
        id, argv[4], argv[5], age, argv[7], salary);
	result = sqlite3_exec(db, buffer, NULL, 0, &error);	
	if (result != SQLITE_OK)
		printf("Error: %s", error);
}

void rm(char* argv[], char* bank_name, int result) {
	sqlite3* db;
	char* error = NULL;
	result = sqlite3_open(bank_name, &db);
	char delete[25];
	int id = atoi(argv[3]);
	sprintf(delete, "DELETE FROM PERSON WHERE id = %d;", id);
	result = sqlite3_exec(db, delete, NULL, 0, &error);
	if (result != SQLITE_OK)
		printf("Error: %s", error);
}

int main(int argc, char** argv) {
	int argument = 0;
	int broken = 0;
	int exit = 0; 
	sqlite3* db;
	
	if (argc > 2 && strcmp(argv[1], "--show") == 0)
		argument = 1;
	else if (argc > 1 && strcmp(argv[1], "--add") == 0)
		argument = 2;
	else if (argc > 1 && strcmp(argv[1], "--rm") == 0)
		argument = 3;
	else if (argc > 1 && strcmp(argv[1], "--create") == 0 && argv[2])
		argument = 4;
	else {
		broken = 1; 
		printf("Use arguments 'show', 'add', 'rm' or 'create'\n");
	} 
	
	if (broken) 
		return 0;
		
	switch(argument) {
		case 1:
			show(db, argv[2], exit);
			break;
		case 2:
			add(argv, argv[2], exit);
			break;
		case 3:
			rm(argv, argv[2], exit);
			break;
		case 4:
			create(argv[2], exit);
			break;
		default:
			break;
	}
	return 0;
}