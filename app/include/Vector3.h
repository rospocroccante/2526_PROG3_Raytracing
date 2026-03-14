// "pragma once" evita che questo file venga incluso piu' volte durante la compilazione
// Tecnologia: direttiva del preprocessore C++ (alternativa a #ifndef/#define/#endif)
#pragma once

// Struct che rappresenta un vettore 3D con componenti float (X, Y, Z)
// Un vettore 3D serve per rappresentare posizioni, direzioni e spostamenti nello spazio 3D
// Tecnologia: struct C++ (simile a una classe ma con membri pubblici di default)
struct Vector3f {
    float X; // Componente orizzontale (sinistra/destra)
    float Y; // Componente verticale (alto/basso)
    float Z; // Componente di profondita' (vicino/lontano)

    // Costruttore di default: crea un vettore (0, 0, 0)
    Vector3f();

    // Costruttore parametrico: crea un vettore con valori specifici (es: Vector3f(1, 2, 3))
    Vector3f(float InX, float InY, float InZ);

    // Operatore meno (-): sottrae due vettori componente per componente
    // Esempio: (3,2,1) - (1,1,1) = (2,1,0)
    // Utile per calcolare la direzione da un punto a un altro
    Vector3f operator-(const Vector3f& InOther) const;

    // Operatore piu' (+): somma due vettori componente per componente
    // Esempio: (1,2,3) + (1,1,1) = (2,3,4)
    // Utile per spostare un punto lungo una direzione
    Vector3f operator+(const Vector3f& InOther) const;

    // Operatore divisione (/): divide ogni componente per uno scalare (un numero singolo)
    // Esempio: (4,6,8) / 2 = (2,3,4)
    // Usato nella normalizzazione per ridurre la lunghezza del vettore
    Vector3f operator/(const float InScalar) const;

    // Operatore moltiplicazione (*): moltiplica ogni componente per uno scalare
    // Esempio: (1,2,3) * 2 = (2,4,6)
    // Utile per scalare (ingrandire/rimpicciolire) un vettore
    Vector3f operator*(const float InScalar) const;

    // Restituisce una copia normalizzata del vettore (stessa direzione, lunghezza = 1)
    // Un vettore normalizzato si chiama "versore" e serve per rappresentare solo la direzione
    // Tecnologia: concetto fondamentale di algebra lineare usato in computer graphics
    Vector3f Normalized() const;

    // Restituisce la lunghezza (magnitudine) del vettore
    // Formula: sqrt(X*X + Y*Y + Z*Z) - teorema di Pitagora esteso al 3D
    float Magnitude() const;

    // Restituisce la lunghezza al quadrato (evita la radice quadrata, piu' veloce per confronti)
    float MagnitudeSquared() const;

    // Prodotto scalare (dot product): misura quanto due vettori puntano nella stessa direzione
    // Risultato > 0: stessa direzione, = 0: perpendicolari, < 0: direzioni opposte
    // Tecnologia: operazione fondamentale nel raytracing per calcolare angoli e illuminazione
    float Dot(const Vector3f& InOther) const;

    // Calcola il vettore riflesso rispetto a una normale (come la luce su uno specchio)
    // InNorm e' la normale della superficie su cui avviene la riflessione
    // Tecnologia: formula di riflessione R = I - 2*dot(I,N)*N, usata per specchi e superfici lucide
    Vector3f Reflect(const Vector3f& InNorm) const;
};
