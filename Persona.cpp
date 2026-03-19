#include <iostream>

#include "Persona.hpp"
#include "Aleatorio.hpp"

//**********************************************
// CONJUNTO DE NOMBRES Y APELLIDOS
//**********************************************

string Nombres[] = {"Mar\241a", "Jos\202", "Marian", "Alba", "Ivana",
"Axel", "Azelet", "David", "Aram", "Angel",
"Isaac", "Denzel", "Fernanda", "Ana", "Jovanna",
"Carolina", "Alejandro", "Alondra", "Jareth", "Mario",
"Paulina", "Miguel", "Marco", "Mayra", "Rodrigo", "Gok\243"};

//**********************************************

string Apellidos[] = {"P\202rez", "G\242mez", "Portugal", "Helleon", "Chenoweth",
"S\240nchez", "G\242nzalez", "Angulo", "Mcgrew", "Dur\242n",
"Espinoza", "Rivera", "Hern\240ndez", "Sortill\242n", "Reyes",
"Inzunza", "Cordero", "Rodr\241guez", "Garc\241a", "Ocejo",
"Boj\242rquez", "Rojas", "Munro", "Murillo", "Real"};

//**********************************************
Persona::Persona()
{
    tiempoEspera = aleatorio(5, 20);

    int nomAleat = aleatorio(0, 25);
    int apAleat = aleatorio(0, 24);
    nombre = Nombres[nomAleat] + " " + Apellidos[apAleat];

    nobleza = (aleatorio(1, 5) <= 2); // Si es 1 o 2, entonces es noble
}

//**********************************************

Persona::Persona(string nom, bool noble)
{
    nombre = nom;
    nobleza = noble;
    tiempoEspera = aleatorio(5, 20);
}

//**********************************************

string Persona::ObtenerNombre() const
{
    return nombre;
}


bool Persona::esNoble() const
{
    return nobleza;
}

int Persona::ObtenerTiempo() const
{
    return tiempoEspera;
}

void Persona::Imprimir()const
{
    std::cout << ObtenerNombre() << " - " <<  (esNoble() ? "[Noble]" : "[Plebeyo]");
}

std::ostream& operator<<(std::ostream& salida, const Persona& p)
{
    p.Imprimir();
    return salida;
}
