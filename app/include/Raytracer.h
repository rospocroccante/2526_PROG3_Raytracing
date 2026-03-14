// Evita inclusioni multiple
#pragma once
#include "Vector3.h" // Serve per il tipo Vector3f (origine e direzione dei raggi)
#include "Scene.h"   // Serve per accedere alla scena (oggetti e luci)
#include "XColor.h"  // Serve per il tipo XColor (colore restituito dal raytracing)

// Struct che rappresenta un raggio (ray) nel raytracing
// Un raggio e' una semiretta definita da un punto di partenza e una direzione
// Immagina un raggio laser: parte da un punto e va dritto in una direzione
// Tecnologia: concetto base del raytracing - si "sparano" raggi dall'occhio nella scena
struct XRay
{
    Vector3f Origin;    // Punto di partenza del raggio (di solito la posizione della camera)
    Vector3f Direction; // Direzione in cui viaggia il raggio (vettore normalizzato)
};

// Struct che contiene le informazioni di un "colpo" (hit) tra un raggio e un oggetto
// Quando un raggio colpisce una sfera, questa struct salva tutti i dettagli dell'impatto
struct RayHit {
    float Distance;       // Distanza dal punto di partenza del raggio al punto di impatto
    const Sphere* Object; // Puntatore alla sfera colpita (const = non modificabile)
    Vector3f Point;       // Punto esatto nello spazio 3D dove e' avvenuto l'impatto
    Vector3f Normal;      // Vettore normale alla superficie nel punto di impatto
                          // (punta "verso fuori" dalla sfera, perpendicolare alla superficie)
};

// Classe principale del motore di raytracing
// Tecnologia: Raytracing - tecnica di rendering che simula il percorso della luce
// Per ogni pixel si lancia un raggio e si calcola cosa colpisce e di che colore e'
class Raytracer
{
public:
    // Calcola il colore di un pixel lanciando un raggio nella scena
    // InRay: il raggio da lanciare
    // InScene: la scena con tutti gli oggetti e le luci
    // InCurrentDepth: profondita' di ricorsione attuale (per limitare le riflessioni multiple)
    // Tecnologia: funzione ricorsiva - si richiama da sola per calcolare le riflessioni
    XColor Raytrace(const XRay& InRay, Scene& InScene, int InCurrentDepth);
};
