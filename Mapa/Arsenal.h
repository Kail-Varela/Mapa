#include <vector>
#include <string>

using namespace std;

class Arsenal {
public:
    // Función que devuelve el arsenal según el nivel
    static vector<string> ObtenerArsenalPorNivel(int nivel) {
        switch (nivel) {
        case 1:
            return { "Espada de Hierro", "Hacha de Piedra", "Lanza Básica" };
        case 2:
            return { "Espada de Acero", "Hacha de Hierro", "Arco de Madera" };
        case 3:
            return { "Espada Mágica", "Hacha Legendaria", "Arco de Fuego" };
        case 4:
            return { "Espada de Diamante", "Hacha de Obsidiana", "Lanza de Rayo" };
        case 5:
            return { "Excálibur", "Mjolnir", "Relámpago Divino" };
        default:
            return { "Espada de Hierro", "Hacha de Piedra", "Lanza Básica" };
        }
    }
};