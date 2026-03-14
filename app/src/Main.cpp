// === PUNTO DI INGRESSO DEL PROGRAMMA ===
// Questo file contiene la funzione main(), il punto di partenza dell'applicazione
// Tecnologia principale: raylib (libreria C per creare finestre e disegnare grafica 2D/3D)

#include "raylib.h"  // Libreria grafica raylib: gestisce finestra, rendering, input e timing
#include <stdio.h>   // Libreria standard C per funzioni di stampa (sprintf)
#include "Scene.h"   // Include la classe Scene che gestisce la scena 3D

// Funzione main: punto di partenza dell'applicazione
int main()
{
    // Dimensioni della finestra di rendering in pixel
    const int screenWidth = 640;   // Larghezza: 640 pixel
    const int screenHeight = 480;  // Altezza: 480 pixel

    // Crea e apre la finestra con le dimensioni specificate e il titolo "Raytracing"
    // Tecnologia: InitWindow e' una funzione di raylib che inizializza il contesto grafico
    InitWindow(screenWidth, screenHeight, "Raytracing");
    //SetTargetFPS(60); // Commentato: non limita gli FPS (il raytracing e' gia' lento di suo)

    // Ottiene il percorso della cartella dove si trova l'eseguibile
    // Utile per caricare risorse (texture, modelli) con percorsi relativi
    const char* app_dir = GetApplicationDirectory();
    TraceLog(LOG_INFO, "Bin directory: %s", app_dir); // Stampa il percorso nel log di debug
    ChangeDirectory(app_dir); // Imposta la cartella di lavoro alla cartella dell'eseguibile

    // Buffer per il testo del titolo della finestra (aggiornato ogni secondo con FPS e delta time)
    char title[100];

    // Crea la scena con le sfere e la luce, passando le dimensioni della finestra
    Scene scene{screenWidth, screenHeight};

    // === GAME LOOP: il ciclo principale dell'applicazione ===
    // Continua a girare finche' l'utente non chiude la finestra (premendo X o ESC)
    // Tecnologia: WindowShouldClose() di raylib controlla se l'utente vuole uscire
    while (!WindowShouldClose())
    {
        // "static" = variabile che mantiene il suo valore tra un frame e l'altro
        // Conta il tempo trascorso per aggiornare il titolo ogni secondo
        static float elapsed = 0;

        // GetFrameTime() restituisce il tempo (in secondi) tra questo frame e il precedente
        // Esempio: a 60 FPS, delta_time = ~0.0167 secondi
        float delta_time = GetFrameTime();

        // GetFPS() restituisce gli FPS (Frames Per Second) attuali
        int fps = GetFPS();

        // Aggiorna il contatore del tempo trascorso
        elapsed += delta_time;

        // Ogni secondo (quando elapsed >= 1.0), aggiorna il titolo della finestra
        // con il delta time e gli FPS attuali (utile per monitorare le performance)
        if (elapsed >= 1.f) {
            elapsed -= 1.f; // Resetta il contatore (sottrae 1 invece di azzerare per precisione)
            sprintf(title, "Delta: %.4f - FPS: %d", delta_time, fps); // Formatta la stringa
            SetWindowTitle(title); // Aggiorna il titolo della finestra
        }

        // === CICLO DI RENDERING ===
        // BeginDrawing() e EndDrawing() delimitano le operazioni di disegno
        // Tecnologia: raylib usa un sistema di "begin/end" per gestire il buffer grafico
        BeginDrawing();
            // Pulisce lo schermo con il colore nero prima di ridisegnare
            ClearBackground(BLACK);

            // Aggiorna e renderizza la scena (lancia tutti i raggi e disegna i pixel)
            scene.Update(delta_time);

        EndDrawing(); // Presenta il frame renderizzato sullo schermo (swap dei buffer)

    }

    // Pulizia delle risorse della scena
    scene.Destroy();

    // Chiude la finestra e libera le risorse grafiche di raylib
    CloseWindow();

    // Restituisce 0 al sistema operativo (= programma terminato con successo)
    return 0;
}
