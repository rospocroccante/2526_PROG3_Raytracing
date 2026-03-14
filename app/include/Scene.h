// Evita inclusioni multiple
#pragma once
#include <vector>    // Libreria standard C++ per array dinamici (std::vector)
#include "Light.h"   // Serve per il tipo Light (luce della scena)
#include "XColor.h"  // Serve per il tipo XColor (colore di sfondo)
#include "Sphere.h"  // Serve per il tipo Sphere (sfere nella scena)

// Classe che rappresenta l'intera scena 3D da renderizzare
// Contiene tutti gli oggetti (sfere), la luce e gestisce il rendering frame per frame
// Tecnologia: classe C++ con sezioni public/private per controllare l'accesso ai dati
class Scene {
public:
    // Costruttore: inizializza la scena con le dimensioni della finestra (larghezza x altezza)
    Scene(int w, int h);

    // Aggiorna e renderizza la scena ad ogni frame
    // delta_time = tempo trascorso dall'ultimo frame (in secondi), utile per animazioni fluide
    void Update(float delta_time);

    // Libera le risorse allocate dalla scena (chiamato alla chiusura del programma)
    void Destroy();

public:
    // Lista dinamica delle sfere nella scena
    // Tecnologia: std::vector e' un array che puo' crescere/ridursi a runtime
    std::vector<Sphere> Spheres;

    // La luce direzionale della scena (una sola luce per semplicita')
    Light Light;

    // Colore di sfondo: il colore mostrato quando un raggio non colpisce nessun oggetto
    XColor BackgroundColor;

private:
    int Width;  // Larghezza della finestra in pixel
    int Height; // Altezza della finestra in pixel
};
