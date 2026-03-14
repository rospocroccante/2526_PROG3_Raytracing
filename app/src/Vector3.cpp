// Implementazione dei metodi della struct Vector3f
// Questo file contiene il codice effettivo delle funzioni dichiarate in Vector3.h

#include "Vector3.h" // Include la dichiarazione della struct Vector3f
#include <cmath>     // Libreria standard C++ per funzioni matematiche (sqrtf)

// Costruttore di default: inizializza tutte le componenti a 0
// Sintassi ": X(0), Y(0), Z(0)" = lista di inizializzazione (modo efficiente per inizializzare i membri)
Vector3f::Vector3f()
    : X(0), Y(0), Z(0) { }

// Costruttore parametrico: inizializza le componenti con i valori passati
Vector3f::Vector3f(float InX, float InY, float InZ)
    : X(InX), Y(InY), Z(InZ) { }

// Sottrazione tra vettori: sottrae ogni componente separatamente
// "const" alla fine significa che questo metodo non modifica il vettore originale
Vector3f Vector3f::operator-(const Vector3f& InOther) const
{
    return Vector3f{X - InOther.X, Y - InOther.Y, Z - InOther.Z};
}

// Somma tra vettori: somma ogni componente separatamente
Vector3f Vector3f::operator+(const Vector3f& InOther) const
{
    return Vector3f{X + InOther.X, Y + InOther.Y, Z + InOther.Z};
}

// Divisione per scalare: divide ogni componente per lo stesso numero
Vector3f Vector3f::operator/(const float InScalar) const
{
    return Vector3f{X / InScalar, Y / InScalar, Z / InScalar};
}

// Moltiplicazione per scalare: moltiplica ogni componente per lo stesso numero
Vector3f Vector3f::operator*(const float InScalar) const
{
    return Vector3f{X * InScalar, Y * InScalar, Z * InScalar};
}

// Normalizzazione: divide il vettore per la sua lunghezza, ottenendo un vettore di lunghezza 1
// "*this" e' un puntatore al vettore corrente (se stesso)
Vector3f Vector3f::Normalized() const
{
    return *this / Magnitude();
}

// Calcola la lunghezza del vettore usando la radice quadrata della lunghezza al quadrato
// sqrtf = square root float (radice quadrata per numeri float)
float Vector3f::Magnitude() const
{
    return sqrtf(MagnitudeSquared());
}

// Lunghezza al quadrato = dot product del vettore con se stesso = X*X + Y*Y + Z*Z
// Piu' veloce di Magnitude() perche' evita la radice quadrata
float Vector3f::MagnitudeSquared() const
{
    return Dot(*this);
}

// Prodotto scalare (dot product): X1*X2 + Y1*Y2 + Z1*Z2
// Risultato fondamentale: dot(A,B) = |A|*|B|*cos(angolo tra A e B)
float Vector3f::Dot(const Vector3f& InOther) const
{
    return X * InOther.X + Y * InOther.Y + Z * InOther.Z;
}

// Riflessione: calcola la direzione riflessa rispetto a una superficie con normale InNorm
// Formula matematica: R = I - 2 * dot(I, N) * N
// Dove I = direzione incidente (questo vettore), N = normale della superficie
// Immagina una pallina che rimbalza su un muro: questa formula calcola la direzione dopo il rimbalzo
Vector3f Vector3f::Reflect(const Vector3f& InNorm) const
{
    return *this - InNorm * (2.f * this->Dot(InNorm));
}
