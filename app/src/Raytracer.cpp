// Implementazione del motore di raytracing
// Questo file contiene il cuore del programma: il calcolo del colore di ogni pixel

#include "Raytracer.h" // Include le struct XRay, RayHit e la classe Raytracer
#include <cmath>       // Funzioni matematiche: sqrtf, powf, fmaxf

// Enum che definisce la strategia di ricerca quando si lancia un raggio nella scena
// Tecnologia: enum class di C++11 (enum fortemente tipizzato, piu' sicuro del classico enum)
enum class ERayCastStrategy
{
    RAYCAST_BEST,  // Trova l'oggetto PIU' VICINO colpito (per il rendering normale)
    RAYCAST_FIRST  // Trova il PRIMO oggetto colpito (per le ombre - basta sapere se c'e' qualcosa)
};

// Dichiarazioni anticipate (forward declarations) delle funzioni helper
// "static" = visibili solo in questo file (non esportate ad altri file)
static bool RaySphereIntersection(const XRay& InRay, const Sphere& InSphere, RayHit& OutHit);
static bool RayCast(const XRay& InRay, Scene& InScene, ERayCastStrategy InStrategy, RayHit& HitOut);

// === FUNZIONE PRINCIPALE DEL RAYTRACING ===
// Calcola il colore visto da un raggio, inclusi illuminazione Phong e riflessioni
// Tecnologia: modello di illuminazione di Phong + ray tracing ricorsivo per le riflessioni
XColor Raytracer::Raytrace(const XRay& InRay, Scene& InScene, int InCurrentDepth)
{
    // LIMITE DI RICORSIONE: massimo 3 "rimbalzi" di riflessione
    // Senza questo limite, due specchi paralleli creerebbero ricorsione infinita
    if (InCurrentDepth > 3) return InScene.BackgroundColor;

    // Lancia il raggio e cerca l'oggetto piu' vicino colpito
    RayHit Hit;
    bool HasHit = RayCast(InRay, InScene, ERayCastStrategy::RAYCAST_BEST, Hit);

    // Se il raggio non colpisce nulla, restituisce il colore di sfondo
    if (!HasHit) return InScene.BackgroundColor;

    // === CALCOLO DELLE OMBRE (Shadow Ray) ===
    // Inverte la direzione della luce: se la luce va verso il basso (0,-1,0),
    // il raggio d'ombra va verso l'alto (0,1,0) - cioe' VERSO la sorgente di luce
    Vector3f InvertedLightDirection = InScene.Light.Direction * -1.f;

    // Bias: piccolo spostamento (0.0001) per evitare "shadow acne"
    // Senza bias, il raggio d'ombra potrebbe colpire lo stesso punto da cui parte
    // a causa di errori di precisione dei numeri float
    static float Bias = 1e-4;

    // Crea un raggio d'ombra dal punto di impatto verso la luce
    // L'origine e' leggermente spostata lungo la normale per evitare auto-intersezione
    XRay ShadowRay;
    ShadowRay.Origin = Hit.Point + (Hit.Normal * Bias);
    ShadowRay.Direction = InvertedLightDirection;

    // Controlla se il raggio d'ombra colpisce qualcosa (= il punto e' in ombra)
    // RAYCAST_FIRST: basta trovare UN oggetto qualsiasi, non serve il piu' vicino
    RayHit ShadowHit;
    bool HasShadowHit = RayCast(ShadowRay, InScene, ERayCastStrategy::RAYCAST_FIRST, ShadowHit);

    // Colore base dell'oggetto colpito (il suo "albedo")
    XColor SphereColor = Hit.Object->Material.Albedo;

    // === MODELLO DI ILLUMINAZIONE DI PHONG ===
    // Phong = Ambient + Diffuse + Specular (3 componenti di luce sommate insieme)
    // Tecnologia: modello di Bui Tuong Phong (1975), standard nella computer graphics

    // --- 1. COMPONENTE AMBIENTALE ---
    // Luce ambientale: una piccola quantita' di luce uniforme ovunque
    // Simula la luce indiretta che rimbalza nell'ambiente (semplificazione)
    // Senza questa, le zone in ombra sarebbero completamente nere
    float AmbientFactor = 0.1f; // 10% del colore base come luce ambientale
    XColor Ambient = SphereColor * AmbientFactor;

    // --- 2. COMPONENTE DIFFUSA (Lambert) ---
    // Luce diffusa: la luce che colpisce direttamente la superficie
    // Usa la legge di Lambert: l'intensita' dipende dall'angolo tra la luce e la superficie
    // dot(luce, normale) = cos(angolo): piu' la superficie e' perpendicolare alla luce,
    // piu' e' illuminata. Se l'angolo e' > 90 gradi, il risultato e' negativo (in ombra)
    // fmaxf(0, ...) evita valori negativi (non esiste luce negativa)
    float Lambert = fmaxf(0, InvertedLightDirection.Dot(Hit.Normal));
    XColor Diffuse = (SphereColor + InScene.Light.Color) * Lambert;

    // --- 3. COMPONENTE SPECULARE ---
    // Luce speculare: il riflesso brillante della luce sulla superficie (il "puntino luminoso")
    // R = direzione della luce riflessa sulla superficie
    Vector3f R = InScene.Light.Direction.Reflect(Hit.Normal);
    // E = direzione dall'oggetto verso la camera (punto di vista)
    Vector3f E = (Hit.Point * -1.f).Normalized();
    // Quanto il riflesso e' allineato con l'occhio (piu' allineato = piu' brillante)
    float SpecularFactor = fmaxf(0, R.Dot(E));
    // powf eleva a potenza: esponenti alti = riflesso piccolo e concentrato (lucido)
    // Tecnologia: esponente di Phong - controlla la "dimensione" del riflesso speculare
    float SpecularInstensity = powf(SpecularFactor, Hit.Object->Material.SpecularShiningFactor);
    // Il colore speculare usa il colore della LUCE (non dell'oggetto)
    XColor Specular = InScene.Light.Color * SpecularInstensity;

    // Somma le tre componenti di Phong
    XColor Phong = Ambient + Diffuse + Specular;

    XColor FinalColor = Phong;

    // === RIFLESSIONE RICORSIVA ===
    // Se l'oggetto ha un fattore di riflessione > 0, calcola cosa si vede nello "specchio"
    // Tecnologia: ray tracing ricorsivo - lancia un nuovo raggio nella direzione riflessa
    if (Hit.Object->Material.ReflectionFactor > 0.f)
    {
        // Crea un nuovo raggio che parte dal punto di impatto nella direzione riflessa
        XRay SecondRay;
        SecondRay.Origin = Hit.Point + (Hit.Normal * Bias); // Spostato per evitare auto-hit
        SecondRay.Direction = InRay.Direction.Reflect(Hit.Normal); // Direzione riflessa

        // RICORSIONE: chiama se stessa con profondita' +1 per calcolare il colore riflesso
        XColor ReflectionColor = Raytrace(SecondRay, InScene, InCurrentDepth + 1);

        // Mescola il colore dell'oggetto con il colore riflesso in base al fattore di riflessione
        // ReflectionFactor = 0.8 significa 80% del colore riflesso viene aggiunto
        FinalColor = FinalColor + ReflectionColor * Hit.Object->Material.ReflectionFactor;
    }

    // Clamp finale: assicura che nessun canale superi 1.0 prima di mostrare il colore
    FinalColor = FinalColor.Clamp();
    return FinalColor;
}

// === INTERSEZIONE RAGGIO-SFERA ===
// Calcola se e dove un raggio colpisce una sfera
// Tecnologia: soluzione geometrica dell'intersezione raggio-sfera
// (alternativa alla soluzione algebrica con equazione di secondo grado)
// Restituisce true se c'e' intersezione, false altrimenti
bool RaySphereIntersection(const XRay& InRay, const Sphere& InSphere, RayHit& OutHit)
{
    // L = vettore dall'origine del raggio al centro della sfera
    Vector3f L = InSphere.Center - InRay.Origin;

    // Tca = proiezione di L sulla direzione del raggio (quanto del percorso
    // verso il centro della sfera e' "lungo" la direzione del raggio)
    float Tca = L.Dot(InRay.Direction);

    // D2 = distanza al quadrato tra il raggio e il centro della sfera
    // (usando il teorema di Pitagora: |L|^2 = Tca^2 + D^2)
    float MagnL2 = L.MagnitudeSquared();
    float D2 = MagnL2 - Tca * Tca;

    // Se la distanza D e' maggiore del raggio, il raggio manca la sfera
    float Radius2 = InSphere.Radius * InSphere.Radius;
    if (D2 > Radius2) return false; // Nessuna intersezione!

    // Thc = "mezza larghezza" della sfera lungo il raggio al punto di intersezione
    float Thc = sqrtf(Radius2 - D2);

    // T0 e T1 = le due distanze dal raggio ai punti di ingresso e uscita dalla sfera
    // (il raggio attraversa la sfera entrando in T0 e uscendo in T1)
    float T0 = Tca - Thc; // Punto di ingresso (piu' vicino)
    float T1 = Tca + Thc; // Punto di uscita (piu' lontano)

    // Assicura che T0 sia il punto piu' vicino
    if (T1 < T0)
    {
        float Temp = T0;
        T0 = T1;
        T1 = Temp;
    }

    // Se T0 e' negativo, il punto di ingresso e' dietro la camera
    // Prova con T1 (punto di uscita) - la camera potrebbe essere DENTRO la sfera
    if (T0 < 0)
    {
        T0 = T1;
        if (T0 < 0) return false; // Entrambi i punti sono dietro la camera, nessuna intersezione
    }

    // Salva i risultati dell'intersezione
    OutHit.Distance = T0;                                          // Distanza al punto di impatto
    OutHit.Object = &InSphere;                                     // Puntatore alla sfera colpita
    OutHit.Point = InRay.Origin + InRay.Direction * T0;           // Calcola il punto di impatto: origine + direzione * distanza
    OutHit.Normal = (OutHit.Point - InSphere.Center).Normalized(); // Normale = dal centro della sfera al punto, normalizzata
    return true; // Intersezione trovata!
}

// === RAYCAST: lancia un raggio e trova l'oggetto colpito ===
// Testa il raggio contro tutte le sfere della scena
// InStrategy: BEST = trova il piu' vicino, FIRST = fermati al primo trovato
bool RayCast(const XRay& InRay, Scene& InScene, ERayCastStrategy InStrategy, RayHit& OutHit)
{
    // Inizializza il "miglior colpo" con distanza infinita
    // Qualsiasi colpo reale sara' piu' vicino
    RayHit BestHit;
    BestHit.Distance = std::numeric_limits<float>::max(); // Valore massimo di un float

    bool HasBestHit = false; // Flag: abbiamo trovato almeno un colpo?

    // Scorre tutte le sfere della scena
    // "auto&" = riferimento automatico al tipo (Sphere& in questo caso)
    // Tecnologia: range-based for loop di C++11
    for(auto& Sphere: InScene.Spheres)
    {
        RayHit Hit;
        // Testa l'intersezione tra il raggio e questa sfera
        bool HasHit = RaySphereIntersection(InRay, Sphere, Hit);

        // Se c'e' intersezione E e' piu' vicina del miglior colpo attuale
        if (HasHit && Hit.Distance < BestHit.Distance) {
            BestHit = Hit;     // Aggiorna il miglior colpo
            HasBestHit = true; // Abbiamo trovato almeno un colpo

            // Se la strategia e' FIRST, basta un colpo qualsiasi (usato per le ombre)
            if (InStrategy == ERayCastStrategy::RAYCAST_FIRST) break;
        }
    }

    // Se abbiamo trovato un colpo, lo copia nel parametro di output
    if (HasBestHit)
    {
        OutHit = BestHit;
    }
    return HasBestHit; // Restituisce true se almeno una sfera e' stata colpita
}
