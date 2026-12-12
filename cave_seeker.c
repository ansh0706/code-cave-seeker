#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

// Nome e versão do programa
//==========================
#define NOME_PROG "code-cave-seeker"
#define VER_PROG "1.0"

#define BLUE "\x1b[34m"
#define RESET "\x1b[0m"

#define CAVE_SIZE 1024
volatile sig_atomic_t cancelar = 0;

// Trata o encerramento pelo teclado
//==================================
void sair(int sinal) {
    cancelar = 1;
    (void)sinal;
}

int main(int argc, char *argv[]) {
    signal(SIGINT, sair);

    printf("=========================================\n");
    printf("%s v%s                  [Ctrl+C] Cancelar\n", NOME_PROG, VER_PROG);
    printf("=========================================\n");

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *arq = fopen(argv[1], "rb");
    if (!arq) {
        perror("Failed to open file");
        return 1;
    }

    unsigned char byte;
    long start = -1, length = 0;
    long pos = ftell(arq);

    while (fread(&byte, 1, 1, arq) == 1) {

		// Verifica se o usuario solicitou o cancelamento
	    //================================================
	    if (cancelar) {
	        printf("\n\nAnalise cancelada pelo usuario.\n");
	        fclose(arq);
	        printf("Obrigado por usar o %s v%s!\n", NOME_PROG, VER_PROG);
	        return 0;
	    }
		
        if (byte == 0x00) {
            if (start == -1) start = ftell(arq) - 1;  
            length++;
        } else {
            if (length >= CAVE_SIZE) 
                printf(BLUE"[+] Code Cave: 0x%ld-0x%ld\n"RESET, start, ftell(arq) - 2);  
            start = -1;
            length = 0;
        }
    }

    if (length >= CAVE_SIZE) 
        printf(BLUE"[+] Code Cave: 0x%ld-0x%ld\n"RESET, start, ftell(arq) - 1); 

    fclose(arq);  
    return 0;
}
