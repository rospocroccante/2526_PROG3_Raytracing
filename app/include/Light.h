// Evita inclusioni multiple
#pragma once
#include "Vector3.h" // Serve per il tipo Vector3f (direzione della luce)
#include "XColor.h"  // Serve per il tipo XColor (colore della luce)

// Struct che rappresenta una luce direzionale nella scena
// Una luce direzionale e' come il sole: illumina tutto da una direzione fissa,
// senza avere una posizione specifica (i raggi sono tutti paralleli)
// Tecnologia: modello di illuminazione direzionale, il tipo piu' semplice di luce nel raytracing
struct Light
{
    Vector3f Direction; // Direzione da cui arriva la luce (es: (0,-1,0) = luce dall'alto verso il basso)
    XColor Color;       // Colore della luce (es: (1,1,1) = luce bianca, (1,0,0) = luce rossa)
};
