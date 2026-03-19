#include <iostream>
#include <thread>
#include <chrono>

#include "ColaMedieval.hpp"
#include "Cola.hpp"
#include "Persona.hpp"
#include "Aleatorio.hpp"

using namespace std;

int main()
{
    srand(time(NULL));

    cout << "===================================" << endl;
    cout << "EXAMEN 1 - El Rey Arturo atiende..." << endl;
    cout << "===================================\n" << endl;

    try{

        // INICIALIZANDO
        ColaMedieval colaCastillo;
        Cola<Persona> registro;

        int tiempoAtencion = aleatorio (120, 240);

        cout << "El rey Arturo atender\240 a cuantas personas pueda en " << tiempoAtencion << " minutos." << endl;
        cout << "El tiempo de atenci\242n por persona es aleatorio." << endl;

        cout << endl;
        system("pause");
        system("CLS");

        // INICIA EL CICLO

        int esperaAgregar = aleatorio(0, 4);

        bool reyOcupado = false;
        Persona personaAtendida;
        int tiempoRestanteAtencion = 0;

        for(int i = 1 ; i <= tiempoAtencion ; ++i){

            if(!reyOcupado && !colaCastillo.EstaVacia()){ // Si el rey esta desocupado y hay gente en la cola...

                // Se le pasa al rey
                personaAtendida = colaCastillo.ObtenerCabeza();
                tiempoRestanteAtencion = personaAtendida.ObtenerTiempo();
                reyOcupado = true;

                // Se añade esa persona al registro de atendidos
                registro.Agregar(personaAtendida);
                colaCastillo.Eliminar();
            }

            if(reyOcupado){ // El rey esta ocupado xd

                --tiempoRestanteAtencion;

                if(tiempoRestanteAtencion <= 0){
                    reyOcupado = false; // Termino, queda libre para el siguiente
                }
            }


            // LLEGA GENTE
            if(esperaAgregar > 0){
                esperaAgregar--;
            }else{
                Persona ciudadano;
                colaCastillo.Agregar(ciudadano);
                esperaAgregar = aleatorio(0, 7);
            }


            // Imprime estatus de la simulacion
            cout << "El Rey Arturo atendera por " << tiempoAtencion << " minutos." << endl;
            cout << "Reloj: " << i << endl << endl;

            if(reyOcupado){
                cout << "\tAtendiendo a: " << personaAtendida;
                cout << "\tTiempo de atencion: " << personaAtendida.ObtenerTiempo() - tiempoRestanteAtencion << endl;
            }else{
                cout << "\tEl Rey Arturo est\240 desocupado." << endl;
            }

            cout << endl;

            cout << "En espera (Nobles: " << colaCastillo.ObtenerNumNobles() << " - Plebeyos: " << colaCastillo.ObtenerNumPlebeyos() << " | Total: " << colaCastillo.ObtenerNumCiudadanos() << ")" << endl;
            cout << colaCastillo;

            std::this_thread::sleep_for(std::chrono::seconds(1));
            system("CLS");

        }

        system("CLS");

        // REPORTE FINAL

        cout << "===================" << endl;
        cout << "SE ACAB\340 EL TIEMPO" << endl;
        cout << "===================" << endl << endl;

        cout << "Termin\242 el tiempo de atenci\242n del rey (Tiempo: " << tiempoAtencion << " min)" << endl;

        cout << "El Rey atendi\242 a un total de: " << registro.ObtenerNumElem() << " ciudadanos.\n" << endl;

        cout << "-> Reporte rey:" << endl;

        if(reyOcupado){
            cout << "Terminar\240 de atender a: " << personaAtendida << endl;
        }else{
            cout << "Termin\242 desocupada." << endl;
        }

        // Al final de la simulación debe imprimir un listado de los ciudadanos que fueron atendidos por el Rey (en orden de atención).

        cout << "Lista de atendidos:" << endl;
        while(!registro.EstaVacia()){
            cout << "- " << registro.ObtenerCabeza() << endl;
            registro.Eliminar();
        }

        // Lista de espera final
        cout << "\n\n";
        cout << "- - - - -" << endl;
        cout << "Quedaron " << colaCastillo.ObtenerNumCiudadanos() << " personas por atender:" << endl;

        if(!colaCastillo.EstaVacia()){

            while(!colaCastillo.EstaVacia()){
                cout << "- " << colaCastillo.ObtenerCabeza() << " (Iba a tardar " << colaCastillo.ObtenerCabeza().ObtenerTiempo() << " min)" << endl;
                colaCastillo.Eliminar();
            }
        }

        cout << endl;
        cout << "\n\nSimulaci\242n terminada." << endl;

    }catch(const char* mensaje){
        cerr << "Error: " << mensaje << endl;
    }catch(const exception &error){
        cerr << "Error: " << error.what();
    }catch(...){
        cerr << "El programa tuvo un error inesperado." << endl;
    }

    system("pause");
    return 0;
}
