#ifndef PERSONA_HPP_INCLUDED
#define PERSONA_HPP_INCLUDED

#include <string>

using std::string;

class Persona{
    friend std::ostream& operator<<(std::ostream& salida, const Persona& p);
public:
    Persona();
    Persona(string nom, bool noble);

    string ObtenerNombre() const;
    int ObtenerTiempo() const;
    bool esNoble() const;

    void Imprimir() const;

private:
    string nombre;
    bool nobleza;
    int tiempoEspera;
};


#endif // PERSONA_HPP_INCLUDED
