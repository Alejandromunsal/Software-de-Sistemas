#define _CRT_SECURE_NO_WARNINGS 

#include "alemunsal.h"

using namespace std;

//Asignar un nombre alternativo a tipos existentes.
typedef char partesRutaC_t[50][100];

// Función para descomponer una ruta de archivo en sus componentes
partesRutaC_t* DescomponeRutaCMal(const char* ruta) {
	
	partesRutaC_t componentesC; // static ARREGLA EL FALLO, pero llamadas posteriores machacan el resultado en el espacio de memoria reservado
	
	//partesRutaC_t* componentesC = (partesRutaC_t*)malloc(sizeof(partesRutaC_t));
	//partesRutaC_t* componentesC = (partesRutaC_t*)new partesRutaC_t;

	char* inicio = (char*)ruta;
	char* fin;
	int i = 0;

	// strchr tiene dos parametros
	// Cadena a analizar y la letra que se busca (caracter)
	// Devuelve NULL si no la contiene, o un puntero a donde se encuentra
	while ((fin = strchr(inicio, '\\')) != NULL) {
		componentesC[i][fin - inicio] = 0; //Inicializamos a cero para que no imprima caracteres extraños
		//(*componentesC)[i][fin - inicio] = 0;  //Al usar malloc tenemos que escribir la siguiente linea
		strncpy(componentesC[i++], inicio, fin - inicio);
		inicio = fin + 1;
	}
	strncpy(componentesC[i], inicio, strlen(inicio)+1); // Añade el último componente. strlen(inicio)+1, el +1 hace que la ultima palabra se escriba correctamente
	componentesC[i + 1][0] = 0; // Termina la matriz con NULL

	return &componentesC;
}


//Definimos la funcion para calcular el numero de componentes
int NumeroComponentes(partesRutaC_t componentesC) {
	
	int res = 0;
	for (size_t i = 0; componentesC[i][0] != 0; i++) {
		res++;
	}
	return res;

}


//Definimos la funcion DescomponeRutaCv2
void DescomponeRutaCv2(const char* ruta, partesRutaC_t &componentesC, int &nroComponentes) {

	char* inicio = (char*)ruta;
	char* fin;
	int i = 0;

	while ((fin = strchr(inicio, '\\')) != NULL) {
		
		componentesC[i][fin - inicio] = 0;
		strncpy(componentesC[i++], inicio, fin - inicio);
		inicio = fin + 1;
	}

	strncpy(componentesC[i], inicio, strlen(inicio) + 1); // Añade el último componente
	componentesC[i + 1][0] = 0; // Termina la matriz con NULL
	nroComponentes = NumeroComponentes(componentesC);

}


void ComePila() { // Ignorar, por ahora
	//Establecemos un buffer de caracteres de tamaño 10000
	char variableLocalGrande[10000];

	//memset establece un buffer de un tamaño determinado 
	//y le pasamos como parametros el buffer -> ($variableLocalGrande), 
	// el caracter que vamos a imprimir -> (W) 
	// y el numero de veces que lo vamos a imprimir -> sizeof(variableLocalGrande)
	memset(&variableLocalGrande, 'W', sizeof(variableLocalGrande)); 
}


vector<string> DescomponeRutaCpp(const char* pruta) {
	string ruta(pruta);
	vector<string> vComponentes;
	string::size_type fin, inicio = 0;

	while ((fin = ruta.find("\\", inicio)) != std::string::npos) {
		vComponentes.push_back(ruta.substr(inicio, fin - inicio));
		inicio = fin + 1;
	}
	vComponentes.push_back(ruta.substr(inicio)); // Añade el último componente
	return vComponentes;
}
