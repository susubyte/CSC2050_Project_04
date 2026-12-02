/*
 * downloader.c - Processes a file containing URLs for the files to be downloaded.
 * 		  Also limits the max amount of processes running at a time.
 * Usage: ./downloader <download_files> <max_processes>
 * Each line of <download_file> looks like:
 * 	<output_name> <url> [max_seconds]
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define NAMELEN 256
#define URLLEN 1024
#define SECSLEN 16

int start_download(const char *name, const char *url, const char *secs);

int main(int argc, char *argv[]) {
	if (argc != 3) {
		printf("Wrong Number of Arguments.\n");
		return 1;
	}
	
	const char *filename = argv[1];
	int max = atoi(argv[2]);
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
	size_t buffer_size = 0;
	int line_num = 0;
	int running = 0;

	while (getline(&line, &buffer_size, fp) != -1) {
		line_num++;
		
		/* Parses each line for the file name, url, and seconds */
		char name[NAMELEN], url[URLLEN], secs[SECSLEN];
		int n = sscanf(line, "%255s %1023s %15s", name, url, secs);
		
		/* Skips lines with too few fields */
		if (n < 2) {
			continue;
		}

		/* Limits the max amount of child processes running */
		if (running == max) {
			wait(NULL);
			running--;
		}

		/* Creates the processes */
		int pid = start_download(name, url, n == 3 ? secs : NULL);
		
		/* If the fork() fails, report it */
		if (pid == -1) {
			perror("fork");
			continue;
		}

		running++;
		printf("process %d processing line #%d\n", pid, line_num);
	}
	
	/* Waits for the remaining number of child processes to finish */
	while (running > 0) {
		wait(NULL);
		running--;
	}

	free(line);
	fclose(fp);
	return 0;
}

/*
 * Starts one download by forking a child that runs curl.
 * Returns the child's pid to the parent, or -1 if the fork failed.
 */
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
