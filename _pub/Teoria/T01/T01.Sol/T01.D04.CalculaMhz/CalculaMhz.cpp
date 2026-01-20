#include <stdio.h>
#include <conio.h>
#include <locale.h>
#include <iostream>

int main(void)
// alternativas a la definición de main:
//int main(int argc, char *argv[])
//int main(int argc, char *argv[], char *envp[])
{
	setlocale(LC_ALL, "Spanish");
	lconv* conventions = localeconv();
	
	int vector[] = { 0, 1, 2, 3, 4, 5 };// {-858993455, 858993455, 858345455, -8589934345, 858993235, -332123 };

	conventions = (lconv*)vector;

	for (int i = 0; i <= sizeof(vector)/sizeof(vector[0]); i++)
	{
		std::cout << "Elemento " << i << ": " << vector[i] << "\n";
	}

	printf("\nPor favor, pulse una tecla para terminar ...");
	_getch();
	return 0;
}