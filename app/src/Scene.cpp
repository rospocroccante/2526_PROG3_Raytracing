// Implementazione della classe Scene: setup della scena e loop di rendering

#include "Scene.h"     // Include la dichiarazione della classe Scene
#include <raylib.h>    // Libreria grafica raylib: gestisce finestra, input e disegno pixel
#include <numbers>     // Libreria C++20 per costanti matematiche (std::numbers::pi)
#include <cmath>       // Funzioni matematiche (tanf per la tangente)
#include <cstdint>     // Tipi interi a dimensione fissa (uint8_t = intero 0-255)
#include "Raytracer.h" // Include il motore di raytracing

// Costruttore: configura la scena con gli oggetti e la luce
Scene::Scene(int InWidth, int InHeight)
{
    Width = InWidth;   // Salva la larghezza della finestra
    Height = InHeight; // Salva l'altezza della finestra

    // === CREAZIONE DELLE SFERE ===

    // Sfera 1: ROSSA, a sinistra, poco lucida, nessuna riflessione
    // Posizione (-1.5, 0, -5): spostata a sinistra di 1.5, centrata in altezza, a profondita' -5
    Sphere Sphere01{Vector3f{-1.5, 0, -5}, 1.f}; // Centro e raggio = 1
    Sphere01.Material.Albedo = {1, 0, 0};          // Colore rosso puro (R=1, G=0, B=0)
    Sphere01.Material.SpecularShiningFactor = 40;   // Riflesso speculare medio (poco lucida)
    Sphere01.Material.ReflectionFactor = 0.f;       // Nessuna riflessione dell'ambiente

    // Sfera 2: VERDE, a destra, lucida, molto riflettente (quasi uno specchio)
    Sphere Sphere02{Vector3f{1.5, 0, -5}, 1.f};
    Sphere02.Material.Albedo = {0, 1, 0};          // Colore verde puro
    Sphere02.Material.SpecularShiningFactor = 80;   // Riflesso speculare alto (lucida)
    Sphere02.Material.ReflectionFactor = 0.8f;      // 80% di riflessione (quasi uno specchio)

    // Sfera 3: BLU, in basso, molto lucida, nessuna riflessione
    Sphere Sphere03{Vector3f{0, -1.5, -5}, 1.f};
    Sphere03.Material.Albedo = {0, 0, 1};          // Colore blu puro
    Sphere03.Material.SpecularShiningFactor = 1000; // Riflesso speculare altissimo (tipo metallo lucido)
    Sphere03.Material.ReflectionFactor = 0.f;       // Nessuna riflessione dell'ambiente

    // Aggiunge le sfere alla lista (push_back = aggiungi alla fine del vettore)
    Spheres.push_back(Sphere01);
    Spheres.push_back(Sphere02);
    Spheres.push_back(Sphere03);

    // === CONFIGURAZIONE DELLA LUCE ===
    Light.Direction = {0, -1, 0}; // Luce che punta verso il basso (come il sole a mezzogiorno)
    Light.Color = {1, 0, 0};     // Luce rossa (influenza il colore di tutti gli oggetti)

    // Colore di sfondo nero (quando il raggio non colpisce nulla)
    BackgroundColor = {0, 0, 0};
}

// Funzione chiamata ad ogni frame: lancia un raggio per ogni pixel dello schermo
void Scene::Update(float InDeltaTime)
{
    // === SETUP DELLA CAMERA (variabili "static" = calcolate solo una volta) ===

    // Aspect ratio = rapporto larghezza/altezza (es: 640/480 = 1.333)
    // Serve per evitare che l'immagine appaia deformata (schiacciata o allungata)
    static float AspectRatio = static_cast<float>(Width) / static_cast<float>(Height);

    // FOV (Field of View) = angolo di visione verticale della camera in gradi
    // 60 gradi e' un valore realistico simile all'occhio umano
    static float VerticalFovDegrees = 60.f;

    // Converte meta' del FOV da gradi a radianti (le funzioni trigonometriche usano radianti)
    // Formula: radianti = gradi * pi / 180
    static float HalfFovRads = (VerticalFovDegrees * 0.5f) * std::numbers::pi / 180.f;

    // tanf(angolo) calcola la tangente, che determina quanto e' "largo" il piano di proiezione
    // Tecnologia: proiezione prospettica - oggetti lontani appaiono piu' piccoli
    static float Fov = tanf(HalfFovRads);

    // Posizione della camera all'origine (0,0,0) - il "punto di vista" dell'osservatore
    static Vector3f CameraPosition{0, 0, 0};

    // Crea l'oggetto Raytracer che calcolera' il colore di ogni pixel
    static Raytracer Raytracer;

    // === LOOP DI RENDERING: scorre ogni pixel dello schermo ===
    // Per ogni pixel, lancia un raggio dalla camera attraverso quel pixel nella scena
    for(int H=0; H < Height; ++H)  // Scorre le righe (dall'alto verso il basso)
    {
        for(int W=0; W < Width; ++W)  // Scorre le colonne (da sinistra a destra)
        {
            // === STEP 1: Coordinate NDC (Normalized Device Coordinates) ===
            // Converte le coordinate pixel (es: 320, 240) in coordinate normalizzate [0, 1]
            // Il +0.5f centra il raggio nel mezzo del pixel (non nell'angolo)
            float NDC_X = (static_cast<float>(W) + 0.5f) / static_cast<float>(Width);  // [0, 1]
            float NDC_Y = (static_cast<float>(H) + 0.5f) / static_cast<float>(Height); // [0, 1]

            // === STEP 2: Coordinate sul piano di proiezione [-1, 1] ===
            // Mappa [0,1] -> [-1,1]: il centro dello schermo diventa (0,0)
            // Y e' invertito perche' sullo schermo Y cresce verso il basso,
            // ma nel mondo 3D Y cresce verso l'alto
            float Plane_X = (2.f * NDC_X) - 1.f;  // [-1, 1]
            float Plane_Y = 1.f - (2.f * NDC_Y);  // [-1, 1] (invertito)

            // === STEP 3: Applica FOV e Aspect Ratio ===
            // Moltiplica per il FOV per ottenere la prospettiva corretta
            // Moltiplica X anche per l'AspectRatio per compensare schermi non quadrati
            Plane_X = Plane_X * AspectRatio * Fov;
            Plane_Y = Plane_Y * Fov;

            // === STEP 4: Calcola la direzione del raggio ===
            // Il raggio parte dalla camera e va verso il punto sul piano di proiezione
            // Il piano di proiezione e' a Z = -1 (davanti alla camera)
            Vector3f RayDirection = Vector3f{Plane_X, Plane_Y, CameraPosition.Z -1.f} - CameraPosition;
            RayDirection = RayDirection.Normalized(); // Normalizza per avere una direzione pura

            // === STEP 5: Crea il raggio e calcola il colore ===
            XRay PixelRay{CameraPosition, RayDirection}; // Raggio con origine e direzione

            // Lancia il raggio nella scena e ottiene il colore del pixel
            // Il parametro "1" indica la profondita' di ricorsione iniziale (per le riflessioni)
            XColor PixelColor = Raytracer.Raytrace(PixelRay, *this, 1);

            // === STEP 6: Converte il colore da float [0,1] a byte [0,255] ===
            // Lo schermo usa valori 0-255 per ogni canale colore
            // static_cast<uint8_t> converte il float in un intero senza segno a 8 bit
            uint8_t R = static_cast<uint8_t>(PixelColor.R * 255.f);
            uint8_t G = static_cast<uint8_t>(PixelColor.G * 255.f);
            uint8_t B = static_cast<uint8_t>(PixelColor.B * 255.f);

            // === STEP 7: Disegna il pixel sullo schermo ===
            // Tecnologia: DrawPixel e' una funzione di raylib che colora un singolo pixel
            // Il quarto valore (255) e' l'alfa (opacita' totale)
            DrawPixel(W, H, {R, G, B, 255});
        }
    }
}

// Metodo per liberare risorse (attualmente vuoto, ma pronto per future espansioni)
void Scene::Destroy()
{

}
