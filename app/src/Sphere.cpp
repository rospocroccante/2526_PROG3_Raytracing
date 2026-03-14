// Implementazione dei metodi della struct Sphere

#include "Sphere.h" // Include la dichiarazione della struct Sphere

// Costruttore: inizializza il centro e il raggio della sfera
// Il materiale (Material) viene inizializzato con i valori di default della struct XMaterial
// La lista di inizializzazione ": Center(InCenter), Radius(InRadius)" assegna i valori ai membri
Sphere::Sphere(const Vector3f& InCenter, float InRadius)
    : Center(InCenter), Radius(InRadius) {}
