// Implementazione dei metodi della struct XColor

#include "XColor.h" // Include la dichiarazione della struct XColor

// Costruttore di default: delega al costruttore parametrico con valori (0, 0, 0) = nero
// Tecnologia: "constructor delegation" di C++11, un costruttore chiama un altro costruttore
XColor::XColor() :
    XColor(0, 0, 0) {}

// Costruttore parametrico: inizializza R, G, B con i valori passati
XColor::XColor(float InR, float InG, float InB)
    : R(InR), G(InG), B(InB) {}

// Moltiplica ogni componente del colore per uno scalare
// Utile per regolare l'intensita' di un colore (es: applicare un fattore di ombra)
XColor XColor::operator*(float InScalar) const
{
    return {R * InScalar, G * InScalar, B * InScalar};
}

// Somma due colori componente per componente (miscelazione additiva della luce)
// Usato per combinare le varie componenti di illuminazione (ambiente + diffusa + speculare)
XColor XColor::operator+(const XColor& InOther) const
{
    return {R + InOther.R, G + InOther.G, B + InOther.B};
}

// Clamping: limita ogni componente al massimo di 1.0
// L'operatore ternario (condizione ? se_vero : se_falso) controlla ogni componente:
// se il valore e' maggiore di 1.0 lo imposta a 1.0, altrimenti lo lascia com'e'
// Necessario perche' sommando piu' luci il colore potrebbe superare il massimo rappresentabile
XColor XColor::Clamp() const
{
    XColor Result;
    Result.R = R > 1.f ? 1.f : R; // Se R > 1.0, usa 1.0; altrimenti tieni R
    Result.G = G > 1.f ? 1.f : G; // Se G > 1.0, usa 1.0; altrimenti tieni G
    Result.B = B > 1.f ? 1.f : B; // Se B > 1.0, usa 1.0; altrimenti tieni B
    return Result;
}
