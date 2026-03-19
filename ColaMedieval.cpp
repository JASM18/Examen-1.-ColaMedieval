#include <iostream>

#include "ColaMedieval.hpp"

//**********************************************
// CONSTRUCTORES
//**********************************************

ColaMedieval::ColaMedieval()
{
    numElem = 0;
    numNobles = 0;
    numPlebeyos = 0;
    cabeza = nullptr;
    ultimo = nullptr;
    ultimoNoble = nullptr;
}

//***********************************

ColaMedieval::~ColaMedieval()
{
    Vaciar();
}

//***********************************
// MÉTODOS PUBLICOS
//***********************************

void ColaMedieval::Agregar(Persona p)
{
    try{
        Elemento *nuevo = new Elemento(p, nullptr);

        if(EstaVacia()){

            cabeza = nuevo;
            ultimo = nuevo;

            if(p.esNoble()){
                ultimoNoble = nuevo;
                ++numNobles;
            }else{
                ++numPlebeyos;
            }

        }else{ // Aquí ya hay elementos en la cola

            if(p.esNoble()){ // Si metemos un noble

                // Hay dos casos, ya había nobles o es el primer noble
                if(ultimoNoble == nullptr){ // Es el primer noble, así que se va a primera fila

                    nuevo->siguiente = cabeza;
                    cabeza = nuevo;
                    ultimoNoble = nuevo;

                }else{ // Ya había nobles en la cola

                    nuevo->siguiente = ultimoNoble->siguiente;
                    ultimoNoble->siguiente = nuevo;

                    if(ultimoNoble == ultimo){
                        ultimo = nuevo;
                    }

                    ultimoNoble = nuevo;
                }

                ++numNobles;

            }else{ // Si metemos a un cualquiera
                ultimo->siguiente = nuevo;
                ultimo = nuevo;

                ++numPlebeyos;
            }
        }

        ++numElem;

    }catch(const std::bad_alloc&){
        throw ColaNoMemoria();
    }
}

//***********************************

Persona ColaMedieval::ObtenerCabeza() const
{
    if(EstaVacia()){
        throw ColaVacia();
    }

    return cabeza->ciudadano;
}

//***********************************

Persona ColaMedieval::ObtenerUltimo() const
{
    if(EstaVacia()){
        throw ColaVacia();
    }

    return ultimo->ciudadano;
}

//***********************************

void ColaMedieval::Eliminar()
{

    if(EstaVacia()){
        throw ColaVacia();
    }

    Elemento *porBorrar = cabeza;
    cabeza = cabeza->siguiente;

    if(porBorrar->ciudadano.esNoble()){

        --numNobles;

        if(porBorrar == ultimoNoble){
            ultimoNoble = nullptr;
        }

    }else{
        --numPlebeyos;
    }

    delete porBorrar;
    --numElem;

    if(cabeza == nullptr){
        ultimo = nullptr;
    }

}

//***********************************

int ColaMedieval::ObtenerNumNobles() const
{
    return numNobles;
}

//***********************************

int ColaMedieval::ObtenerNumPlebeyos() const
{
    return numPlebeyos;
}

//***********************************

int ColaMedieval::ObtenerNumCiudadanos() const
{
    return numElem;
}

//***********************************

bool ColaMedieval::EstaVacia() const
{
    if(cabeza == nullptr){
        return true;
    }

    return false;
}

//***********************************

void ColaMedieval::Vaciar()
{
    while(!EstaVacia()) Eliminar();
}

//***********************************

void ColaMedieval::Imprimir() const
{
    if(EstaVacia()){
        return;
    }

    Elemento *visitado = cabeza;

    while(visitado != nullptr){

        std::cout << visitado->ciudadano << std::endl;

        visitado = visitado->siguiente;
    }
}

//***********************************

ColaMedieval::Elemento::Elemento(Persona p, Elemento *sig /*=nullptr*/) : ciudadano(p), siguiente(sig){}

//***********************************
// Implementación de la clase ColaVacia
//***********************************

ColaMedieval::ColaVacia::ColaVacia() throw() {}

//***********************************

ColaMedieval::ColaNoMemoria::ColaNoMemoria() throw(){}

//***********************************

const char *ColaMedieval::ColaVacia::what() const throw()
{
    return "La Cola se encuentra vac\241a.";
}

//***********************************

const char *ColaMedieval::ColaNoMemoria::what() const throw()
{
    return "No hay memoria disponible.";
}

//***********************************

std::ostream & operator<<(std::ostream & salida, const ColaMedieval &cola)
{
    cola.Imprimir();
    return salida;
}
