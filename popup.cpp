#include <iostream>
#include <string>
#include <limits>
#include <gtk/gtk.h>
#include <gst/gst.h>
#include <stdlib.h> // para realpath

// --- Parte GTK/GStreamer ---
static GstElement *player = NULL;
static const char *audio_file = "som.mp3";   // arquivo esperado na mesma pasta
static const char *image_file = "cratos.png";

void play_audio() {
    if (!player) {
        player = gst_element_factory_make("playbin", NULL);

        char fullpath[512];
        if (realpath(audio_file, fullpath) != NULL) {
            gchar *uri = g_strdup_printf("file://%s", fullpath);
            g_object_set(player, "uri", uri, NULL);
            g_free(uri);

            GstBus *bus = gst_element_get_bus(player);
            gst_bus_add_watch(bus, (GstBusFunc) gst_bus_async_signal_func, NULL);
            gst_object_unref(bus);

            gst_element_set_state(player, GST_STATE_PLAYING);
        } else {
            g_printerr("Erro: não encontrei o arquivo de áudio %s\n", audio_file);
        }
    }
}

void create_popup(const char *image_path) {
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);

    GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file_at_scale(image_path, 300, 300, TRUE, NULL);
    GtkWidget *img = gtk_image_new_from_pixbuf(pixbuf);
    g_object_unref(pixbuf);

    gtk_container_add(GTK_CONTAINER(win), img);
    gtk_widget_show_all(win);

    play_audio(); // toca o som ao abrir a janela
}

static gboolean create_popup_step(gpointer data) {
    create_popup(image_file);
    return TRUE; // continua chamando infinitamente
}

// --- Parte Calculadora ---
void exibirMenu() {
    std::cout << "\n--- Calculadora C++ ---\n";
    std::cout << "Escolha a operacao:\n";
    std::cout << "1. Soma (+)\n";
    std::cout << "2. Subtracao (-)\n";
    std::cout << "3. Multiplicacao (*)\n";
    std::cout << "4. Divisao (/)\n";
    std::cout << "--- Operacoes de Bit ---\n";
    std::cout << "5. AND (&)\n";
    std::cout << "6. OR (|)\n";
    std::cout << "7. XOR (^)\n";
    std::cout << "8. NOT (~)\n";
    std::cout << "0. Sair\n";
    std::cout << "Sua escolha: ";
}

int main(int argc, char *argv[]) {
    // Inicializa GTK/GStreamer
    gtk_init(&argc, &argv);
    gst_init(&argc, &argv);

    int escolha;
    do {
        exibirMenu();
        std::cin >> escolha;

        if (std::cin.fail()) {
            std::cout << "Erro: Por favor, insira um numero valido.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (escolha == 0) {
            std::cout << "Saindo da calculadora. Ate mais!\n";
            break;
        }

        if (escolha >= 1 && escolha <= 7) {
            int a, b;
            std::cout << "Digite o primeiro numero (inteiro): ";
            std::cin >> a;
            std::cout << "Digite o segundo numero (inteiro): ";
            std::cin >> b;

            switch (escolha) {
            case 1:
                std::cout << "Resultado: " << a << " + " << b << " = " << (a + b) << std::endl;
                break;
            case 2:
                std::cout << "Resultado: " << a << " - " << b << " = " << (a - b) << std::endl;
                break;
            case 3:
                std::cout << "Resultado: " << a << " * " << b << " = " << (a * b) << std::endl;
                break;
            case 4:
                if (b == 0) {
                    std::cout << "Erro: Divisao por zero!\n";
                }
                else {
                    std::cout << "Resultado: " << a << " / " << b << " = " << (a / b) << std::endl;
                }
                break;
            case 5:
                std::cout << "Resultado: " << a << " & " << b << " = " << (a & b) << std::endl;
                break;
            case 6:
                std::cout << "Resultado: " << a << " | " << b << " = " << (a | b) << std::endl;
                break;
            case 7:
                std::cout << "Resultado: " << a << " ^ " << b << " = " << (a ^ b) << std::endl;
                break;
            }

            // Depois de mostrar o resultado, inicia as janelas infinitas
            g_timeout_add(100, create_popup_step, NULL);
            gtk_main();
        }
        else if (escolha == 8) {
            int a;
            std::cout << "Digite o numero (inteiro): ";
            std::cin >> a;
            std::cout << "Resultado: ~" << a << " = " << (~a) << std::endl;

            // 🔥 Depois de mostrar o resultado, inicia as janelas infinitas
            g_timeout_add(100, create_popup_step, NULL);
            gtk_main();
        }
        else {
            std::cout << "Opcao invalida. Tente novamente.\n";
        }

    } while (escolha != 0);

    if (player) {
        gst_element_set_state(player, GST_STATE_NULL);
        gst_object_unref(player);
    }

    return 0;
}
