// DuoFit - Projeto Integrador II - Ciencia da Computacao - Senac
// Equipe: Nathali, Ana Helena e Gabriel

#include "duofit.h"
#include <stdlib.h>
#include <time.h>

int main(int argc, char** argv) {

    if (!al_init()) {
        printf("Erro ao iniciar o Allegro.\n");
        return 1;
    }
    al_install_keyboard();
    al_install_mouse();
    al_init_primitives_addon();
    al_init_image_addon();
    al_init_font_addon();
    al_init_ttf_addon();

    srand(time(NULL));

    al_set_new_display_option(ALLEGRO_DEPTH_SIZE, 0, ALLEGRO_SUGGEST);

    al_set_new_display_flags(ALLEGRO_OPENGL | ALLEGRO_FULLSCREEN_WINDOW);

    ALLEGRO_DISPLAY* janela = al_create_display(LARGURA, ALTURA);
    if (janela == NULL) {
        printf("Erro ao criar a janela.\n");
        return 1;
    }
    al_set_window_title(janela, "DuoFit");

    // tela cheia: o jogo continua desenhando em 1200 x 750 e o Allegro estica para o monitor
    float largTela = al_get_display_width(janela);
    float altTela = al_get_display_height(janela);
    escala = largTela / LARGURA;
    if (altTela / ALTURA < escala) escala = altTela / ALTURA;   // o menor, para nao deformar
    sobraX = (largTela - LARGURA * escala) / 2;                // centraliza
    sobraY = (altTela - ALTURA * escala) / 2;

    ALLEGRO_TRANSFORM t;
    al_identity_transform(&t);
    al_scale_transform(&t, escala, escala);
    al_translate_transform(&t, sobraX, sobraY);
    al_use_transform(&t);
    // nao deixa desenhar nas faixas pretas (a pista do atletismo vai alem de 1200)
    al_set_clipping_rectangle(sobraX, sobraY, LARGURA * escala, ALTURA * escala);

    int subidas = 0;
    while (!al_filename_exists("assets/bola.png") && subidas < 3) {

        al_change_directory("..");
        subidas++;
    }

    // icone carregado depois do ajuste de pasta
    ALLEGRO_BITMAP* icone = al_load_bitmap("assets/icone.png");
    if (icone != NULL) {
        al_set_display_icon(janela, icone);
    }

    if (!carregar_recursos()) {
        printf("Erro: nao achei as imagens. Coloque a pasta assets junto do projeto.\n");
        liberar_recursos();
        al_destroy_display(janela);
        return 1;
    }

    carregar_recorde();

    // fase 0 = menu, 1 = handebol, 2 = atletismo, 3 = basquete
    int fase = 0;
    bool rodando = true;

    while (rodando) {
        if (fase == 0) {
            fase = mostrar_menu();
            if (fase == 1) {
                pontosTotal = 0;
                for (int i = 0; i < 3; i++) pontosPorFase[i] = 0;
            }
            if (fase == 0) rodando = false;
        }
        else {
            int resultado;
            if (fase == 1) resultado = jogar_handebol();
            else if (fase == 2) resultado = jogar_atletismo();
            else resultado = jogar_basquete();

            if (resultado == FECHAR_JOGO) rodando = false;
            else if (resultado == PROXIMA_FASE && fase < 3) fase++;
            else fase = 0;
        }
    }

    liberar_recursos();
    if (icone != NULL) al_destroy_bitmap(icone);
    al_destroy_display(janela);
    return 0;
}
