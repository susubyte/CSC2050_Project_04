#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define NAMELEN 256
#define URLLEN 1024
#define SECSLEN 16

int start_download(const char *name, const char *url, const char *secs);

int main(int argv, char *argc[]) {
	if (argv != 3) {
		printf("Wrong Number of Arguments.\n");
		return 1;
	}
	const char *filename = argc[1];
	int max = atoi(argc[2]);
	if (max < 1) {
		printf("Give a maximum number of downloading process greater than zero.\n");
		return 1;
	}

	FILE *fp = fopen(filename, "r");
	if (fp == NULL) {
		perror("fopen");
		return 1;
	}

	char *line = NULL;
	size_t buffer = 0;
	int line_num = 0;
	int running = 0;

	while (getline(&line, &buffer, fp) != -1) {
		line_num++;
		char name[NAMELEN], url[URLLEN], secs[SECSLEN];
		int n = sscanf(line, "%255s %1023s %15s", name, url, secs);
		if (n < 2) {
			continue;
		}

		if (running == max) {
			wait(NULL);
			running--;
		}

		int pid = start_download(name, url, n == 3 ? secs : NULL);
		if (pid == -1) {
			perror("fork");
			continue;
		}
		running++;
	
		printf("process %d processing line #%d\n", pid, line_num);
	}
	
	while (running > 0) {
		wait(NULL);
		running--;
	}

	free(line);
	fclose(fp);
	return 0;
}

int start_download(const char *name, const char *url, const char *secs) {
	pid_t pid = fork();

	if (pid == 0) {
		const char *args[8];
		int i = 0;

		args[i++] = "curl";
		if (secs != NULL) {
			args[i++] = "-m";
			args[i++] = secs;
		}
		args[i++] = "-o";
		args[i++] = name;
		args[i++] = "-s";
		args[i++] = url;
		args[i] = NULL;

		execvp("curl", (char *const *)args);

		perror("execvp");
		exit(1);
	}

	return pid;
}
