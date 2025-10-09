#pragma once

#include <filesystem>
#include <string>
#include <vector>
#include <iostream>

namespace fs = std::filesystem;
using namespace std;

class AssetManager {
private:
    fs::path assetsPath;

public:
    AssetManager(const string& assetsDir = "assets") {
        assetsPath = assetsDir;

        // Si no encuentra assets en la ruta actual, busca en directorios superiores
        if (!fs::exists(assetsPath)) {
            cout << "'assets' no encontrado en: " << fs::current_path() << endl;

            // Intenta subir niveles de directorio
            vector<string> rutasIntento = {
                assetsDir,
                "../" + assetsDir,
                "../../" + assetsDir,
                "../../../" + assetsDir
            };

            bool encontrado = false;
            for (const auto& ruta : rutasIntento) {
                if (fs::exists(ruta)) {
                    assetsPath = ruta;
                    cout << "✓ Carpeta 'assets' encontrada en: " << fs::absolute(assetsPath) << endl;
                    encontrado = true;
                    break;
                }
            }

            if (!encontrado) {
                cerr << "✗ Error: No se encuentra la carpeta 'assets'" << endl;
                cerr << "Directorio actual: " << fs::current_path() << endl;
            }
        }
        else {
            cout << "✓ Assets encontrado en: " << fs::absolute(assetsPath) << endl;
        }
    }

    string getTexturePath(const string& filename) {
        return (assetsPath / "textures" / filename).string();
    }

    string getFontPath(const string& filename) {    
        return (assetsPath / "fonts" / filename).string();
    }

    string getSoundPath(const string& filename) {
        return (assetsPath / "sounds" / filename).string();
    }

    string getMusicPath(const string& filename) {
        return (assetsPath / "music" / filename).string();
    }

    bool fileExists(const string& filepath) {
        return fs::exists(filepath);
    }

    fs::path getAssetsPath() const {
        return assetsPath;
    }
};