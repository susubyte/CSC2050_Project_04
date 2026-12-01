#include <stdout.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define NAMELEN 256
#define URLLEN 1024
#define SECSLEN 16

pid_t start_download(char *name, char *url, char *secs);

int main(int argv, char *argc[]) {
	if (argv != 3) {
		printf("Wrong Number of Arguments.\n");
		return 1;
	}
	const char *filename = argv[1];
	int max = atoi(arg[2]);
	if (max < 1) {
		printf("Give a maximum number of downloading process greater than zero.\n");
		return 1;
	}

	FILE *fp = fopen(filename, "r");

	char *line - NULL;
	size_t buffer = 0;
	int line_num = 0;

	while (getline(&line, &buffer, fp) != -1) {
		line_num++;
		char name[NAMELEN], url[URLLEN], secs[SECSLEN];
		int n = sscanf(line, "%255s, %1023s, %15s", name, url, secs);
		start_download(name, url, secs);
	}

	return 0;
}

int start_download(const char *name, const char *url, const char *secs) {
	pid_t pid = fork();

	if (pid < 0) {
		perror("fork");
		return pid;
	} else if (pid == 0) {
		exit(0);
	}

	wait(NULL);
	return pid;
}
