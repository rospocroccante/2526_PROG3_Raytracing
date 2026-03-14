// Evita inclusioni multiple
#pragma once
#include "Vector3.h" // Serve per il tipo Vector3f (posizione del centro della sfera)
#include "XColor.h"  // Serve per il tipo XColor (colore del materiale)

// Struct che rappresenta il materiale di un oggetto (come appare visivamente)
// Il materiale definisce come un oggetto interagisce con la luce
// Tecnologia: modello di materiale per l'illuminazione di Phong
struct XMaterial
{
    // Albedo = il colore base dell'oggetto (es: rosso, verde, blu)
    // In fisica, "albedo" indica quanta luce viene riflessa da una superficie
    XColor Albedo;

    // Fattore di brillantezza speculare: controlla quanto e' "lucido" l'oggetto
    // Valori bassi (es: 10) = riflesso ampio e sfumato (plastica opaca)
    // Valori alti (es: 1000) = riflesso piccolo e concentrato (metallo lucido)
    // Tecnologia: esponente speculare nel modello di Phong
    float SpecularShiningFactor;

    // Fattore di riflessione: quanto l'oggetto riflette l'ambiente circostante (0.0 - 1.0)
    // 0.0 = nessuna riflessione (oggetto opaco)
    // 1.0 = riflessione totale (specchio perfetto)
    float ReflectionFactor;
};

// Struct che rappresenta una sfera nella scena 3D
// La sfera e' la forma geometrica piu' semplice da usare nel raytracing
// perche' l'intersezione raggio-sfera si calcola con una formula matematica diretta
struct Sphere
{
    Vector3f Center; // Posizione del centro della sfera nello spazio 3D
    float Radius;    // Raggio della sfera (distanza dal centro alla superficie)
    XMaterial Material; // Materiale che definisce l'aspetto della sfera

    // Costruttore: crea una sfera con centro e raggio specificati
    Sphere(const Vector3f& InCenter, float InRadius);
};
