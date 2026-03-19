#ifndef COLAMEDIEVAL_HPP_INCLUDED
#define COLAMEDIEVAL_HPP_INCLUDED

#include <exception>
#include "Persona.hpp"

class ColaMedieval {
    friend std::ostream& operator<<(std::ostream& salida, const ColaMedieval& cola);

public:

    ColaMedieval();

    ~ColaMedieval();

    void Agregar(Persona p);

    Persona ObtenerCabeza() const;
    Persona ObtenerUltimo() const;

    void Eliminar();

    int ObtenerNumNobles() const;
    int ObtenerNumPlebeyos() const;
    int ObtenerNumCiudadanos() const;

    bool EstaVacia() const;
    void Vaciar();

    void Imprimir() const;

    class ColaVacia : public std::exception {
    public:
        /** \brief Constructor por defecto de la excepci&oacute;n PilaVacia.
         */
        ColaVacia() throw();

        /** \brief Devuelve una descripci&oacute;n del error al intentar operar con una pila vac&iacute;a.
         *
         * \return Cadena de caracteres con el mensaje de error.
         */
        virtual const char *what() const throw();
    };

    class ColaNoMemoria : public std::exception {
    public:
        /** \brief Constructor por defecto de la excepci&oacute;n PilaNoMemoria.
         */
        ColaNoMemoria() throw();

        /** \brief Devuelve una descripci&oacute;n del error cuando no haya memoria disponible.
         *
         * \return Cadena de caracteres con el mensaje de error.
         */
        virtual const char *what() const throw();
    };

private:

    int numElem;
    int numNobles;
    int numPlebeyos;

    struct Elemento{
        Persona ciudadano;
        Elemento *siguiente;

        Elemento(Persona ciudadano, Elemento *sig = nullptr); // Constructor de Elemento
    };

    Elemento *cabeza;
    Elemento *ultimo;

    Elemento *ultimoNoble;

};


#endif // COLAMEDIEVAL_HPP_INCLUDED
