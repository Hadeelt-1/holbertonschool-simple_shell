#include "shell.h"

/**
 * print_env - Prints the current environment
 *
 * Return: Always 0
 */
int print_env(void)
{
	char **variable;

	for (variable = environ; *variable != NULL; variable++)
		printf("%s\n", *variable);
	return (0);
}
