#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

/**
 * main - Entry point for the simple shell
 *
 * Return: Always 0 (Success)
 */
int main(void)
{
	char *line = NULL;
	size_t capacity = 0;
	ssize_t length;
	int interactive;

	interactive = isatty(STDIN_FILENO);
	while (1)
	{
		if (interactive)
			printf("($) ");
		length = getline(&line, &capacity, stdin);
		if (length == -1)
			break;
		if (strcmp(line, "exit\n") == 0)
			break;
	}
	free(line);
	return (0);
}
