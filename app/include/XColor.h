// Evita inclusioni multiple di questo file
#pragma once

// Struct che rappresenta un colore RGB con valori float (da 0.0 a 1.0)
// R=Red(rosso), G=Green(verde), B=Blue(blu) - i tre colori primari della luce
// Tecnologia: modello di colore RGB, standard nella computer graphics
// I valori vanno da 0.0 (nessuna luce) a 1.0 (massima intensita')
struct XColor
{
    float R; // Componente Rossa (0.0 = niente rosso, 1.0 = rosso pieno)
    float G; // Componente Verde (0.0 = niente verde, 1.0 = verde pieno)
    float B; // Componente Blu (0.0 = niente blu, 1.0 = blu pieno)

    // Costruttore di default: crea un colore nero (0, 0, 0)
    XColor();

    // Costruttore parametrico: crea un colore con valori specifici
    // Esempio: XColor(1, 0, 0) = rosso puro, XColor(1, 1, 1) = bianco
    XColor(float InR, float InG, float InB);

    // Moltiplicazione per scalare: rende il colore piu' chiaro o piu' scuro
    // Esempio: rosso(1,0,0) * 0.5 = rosso scuro(0.5, 0, 0)
    XColor operator*(float InScalar) const;

    // Somma di colori: mescola due colori insieme (miscelazione additiva)
    // Esempio: rosso(1,0,0) + verde(0,1,0) = giallo(1,1,0)
    XColor operator+(const XColor& InOther) const;

    // Limita ogni componente al massimo di 1.0 (evita colori "troppo luminosi")
    // Se un valore supera 1.0 viene riportato a 1.0
    // Tecnologia: operazione di "clamping", necessaria perche' i calcoli di luce
    // possono produrre valori > 1.0 che non sono rappresentabili su schermo
    XColor Clamp() const;
};
