#include "callback.h"

#define size 256

int main(int argc, char** argv) {
	int show = 0; int add = 0; int rm = 0;
	int broken = 1;
	
	if (argc > 1 && strcmp(argv[1], "--show") == 0)
		show += 1;
	if (argc > 1 && strcmp(argv[1], "--add") == 0)
		add += 1;
	if (argc > 1 && strcmp(argv[1], "--rm") == 0)
		rm += 1;
	if (argc > 2) 
		broken = 0;
	else {
		broken = 0; 
		printf("Use arguments 'show', 'add' or 'rm'\n");
	} 

	sqlite3* db;
	int exit = 0; 
	char* error = NULL;

	exit = sqlite3_open("banco.db", &db);

	const char* data_sql =
		"DROP TABLE IF EXISTS PERSON;"
		"CREATE TABLE IF NOT EXISTS PERSON("
		"ID INT PRIMARY KEY NOT NULL, "
		"NAME TEXT NOT NULL, "
		"SURNAME TEXT NOT NULL, "
		"AGE INT NOT NULL, "
		"ADDRESS CHAR(50), "
		"SALARY REAL);";

	exit = sqlite3_exec(db, data_sql, NULL, 0, &error);

	const char* insert =
	"INSERT INTO PERSON VALUES(1, 'GUSTAVO', 'LIMA', 30, 'RJ', 1640.0);"
	"INSERT INTO PERSON VALUES(2, 'JORGE', 'LUIZ', 25, 'RJ', 7433.2);"
	"INSERT INTO PERSON VALUES(3, 'PAULO', 'SI LVA', 54, 'SP', 3250.0);";
	exit = sqlite3_exec(db, insert, NULL, 0, &error);	

	const char* query = "SELECT * FROM PERSON;";
	printf("TABLE:\n");
	sqlite3_exec(db, query, callback, "PERSON", NULL);

	sqlite3_close(db);

	/* while (broken) {
		char input[size];
		if (fgets(input, sizeof input, stdin) == NULL)
			return 1;
		input[strcspn(input, "\n")] = '\0';
		printf("%s", input);
	}*/
	
	
	return 0;
}