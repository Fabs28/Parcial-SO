#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

void crearDirectorioBackup() {
    if (mkdir("/mnt/c/Users/benny/Desktop/carp/Backups/", 0777) == -1) {
        perror("El directorio puede ya existir");
    }
}

void vigilarArchivo(const char* rutaArchivo) {
    struct stat infoArchivo;
    time_t ultimaModificacion;
    char rutaDestino[600];
    char tiempoStr[80];

    if (stat(rutaArchivo, &infoArchivo) != 0) {
        perror("No se pudo acceder al archivo");
        return;
    }

    ultimaModificacion = infoArchivo.st_mtime;

    printf("Vigilando archivo: %s\n", rutaArchivo);

    while (1) {
        sleep(1);

        if (stat(rutaArchivo, &infoArchivo) != 0) {
            perror("Error al verificar el archivo");
            break;
        }

        if (infoArchivo.st_mtime != ultimaModificacion) {
            printf("Cambio detectado en: %s\n", rutaArchivo);

            time_t tiempoActual = time(NULL);
            struct tm* infoTiempo = localtime(&tiempoActual);

            strftime(tiempoStr, sizeof(tiempoStr), "%Y-%m-%d_%H-%M-%S", infoTiempo);

            snprintf(rutaDestino, sizeof(rutaDestino),
                "/mnt/c/Users/benny/Desktop/carp/Backups/%s_backup.txt", tiempoStr);

            FILE* origen = fopen(rutaArchivo, "r");
            FILE* destino = fopen(rutaDestino, "w");

            if (origen == NULL || destino == NULL) {
                perror("Error al copiar el archivo");
                if (origen) fclose(origen);
                if (destino) fclose(destino);
                return;
            }

            char buffer[1024];
            size_t bytes;

            while ((bytes = fread(buffer, 1, sizeof(buffer), origen)) > 0) {
                fwrite(buffer, 1, bytes, destino);
            }

            fclose(origen);
            fclose(destino);

            printf("Backup creado: %s\n", rutaDestino);

            ultimaModificacion = infoArchivo.st_mtime;
        }
    }
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Uso: %s archivo\n", argv[0]);
        return 1;
    }

    const char* archivo = argv[1];

    crearDirectorioBackup();
    vigilarArchivo(archivo);

    return 0;
}