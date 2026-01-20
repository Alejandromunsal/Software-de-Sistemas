#pragma once

#define _CRT_SECURE_NO_WARNINGS

#include <vector>
#include <string>
#include <string.h>
#include <malloc.h>
#include <stdio.h>
#include <locale.h>
#include <iostream>
#include "boost/filesystem.hpp"

using namespace boost::filesystem;
using namespace std;

typedef char partesRutaC_t[50][100];
partesRutaC_t* DescomponeRutaCMal(const char* ruta);
void DescomponeRutaCv2(const char* ruta, partesRutaC_t &componentesC, int &nroComponentes);
void ComePila();
vector<string> DescomponeRutaCpp(const char* pruta);