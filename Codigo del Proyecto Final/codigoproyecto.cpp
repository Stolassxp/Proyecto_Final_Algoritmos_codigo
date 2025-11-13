#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <shellapi.h>

// Variables globales
HWND areaTexto;
HWND ventanaPrincipal;
char archivoAbierto[500] = "";

// IDs de los menus
#define MENU_ABRIR 1
#define MENU_GUARDAR 2
#define MENU_GUARDAR_COMO 3
#define MENU_SALIR 4
#define MENU_DESHACER 5
#define MENU_COPIAR 6
#define MENU_CORTAR 7
#define MENU_PEGAR 8
#define MENU_BUSCAR 9
#define MENU_INFO 10
#define MENU_MANUAL 11
#define MENU_INTEGRANTES 12

// Declaracion de funciones
LRESULT CALLBACK ProcesamientoVentana(HWND, UINT, WPARAM, LPARAM);
void Abrir(HWND ventana);
void Guardar(HWND ventana);
void GuardarComo(HWND ventana);
void Buscar(HWND ventana);

// Funcion principal de Windows
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {
    WNDCLASSW wc = {0};
    MSG msg = {0};
    
    wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hInstance = hInst;
    wc.lpszClassName = L"MiEditor";
    wc.lpfnWndProc = ProcesamientoVentana;
    
    if (!RegisterClassW(&wc))
        return -1;
    
    // Crear la ventana principal
    ventanaPrincipal = CreateWindowW(
        L"MiEditor",
        L"Editor de Texto - Proyecto Final",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        100, 100, 800, 500,
        NULL, NULL, hInst, NULL
    );
    
    // Bucle de mensajes
    while(GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    return 0;
}

// Funcion que procesa los mensajes de la ventana
LRESULT CALLBACK ProcesamientoVentana(HWND ventana, UINT mensaje, WPARAM wp, LPARAM lp) {
    switch(mensaje) {
        case WM_CREATE: {
            HMENU menuPrincipal, menuArchivo, menuEditar, menuAyuda;
            HFONT fuente;
            
            // Crear menu principal
            menuPrincipal = CreateMenu();
            
            // Menu Archivo
            menuArchivo = CreateMenu();
            AppendMenu(menuArchivo, MF_STRING, MENU_ABRIR, "Abrir");
            AppendMenu(menuArchivo, MF_STRING, MENU_GUARDAR, "Guardar");
            AppendMenu(menuArchivo, MF_STRING, MENU_GUARDAR_COMO, "Guardar como");
            AppendMenu(menuArchivo, MF_SEPARATOR, 0, NULL);
            AppendMenu(menuArchivo, MF_STRING, MENU_BUSCAR, "Buscar");
            AppendMenu(menuArchivo, MF_SEPARATOR, 0, NULL);
            AppendMenu(menuArchivo, MF_STRING, MENU_SALIR, "Salir");
            AppendMenu(menuPrincipal, MF_POPUP, (UINT_PTR)menuArchivo, "Archivo");
            
            // Menu Editar
            menuEditar = CreateMenu();
            AppendMenu(menuEditar, MF_STRING, MENU_DESHACER, "Deshacer");
            AppendMenu(menuEditar, MF_SEPARATOR, 0, NULL);
            AppendMenu(menuEditar, MF_STRING, MENU_COPIAR, "Copiar");
            AppendMenu(menuEditar, MF_STRING, MENU_CORTAR, "Cortar");
            AppendMenu(menuEditar, MF_STRING, MENU_PEGAR, "Pegar");
            AppendMenu(menuPrincipal, MF_POPUP, (UINT_PTR)menuEditar, "Editar");
            
            // Menu Ayuda
            menuAyuda = CreateMenu();
            AppendMenu(menuAyuda, MF_STRING, MENU_INFO, "Informacion");
            AppendMenu(menuAyuda, MF_STRING, MENU_MANUAL, "Manual de usuario");
            AppendMenu(menuAyuda, MF_STRING, MENU_INTEGRANTES, "Integrantes");
            AppendMenu(menuPrincipal, MF_POPUP, (UINT_PTR)menuAyuda, "Ayuda");
            
            SetMenu(ventana, menuPrincipal);
            
            // Crear el area de texto
            areaTexto = CreateWindowExW(
                WS_EX_CLIENTEDGE,
                L"EDIT",
                L"",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | 
                ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_WANTRETURN,
                0, 0, 0, 0,
                ventana, NULL, NULL, NULL
            );
            
            // Poner fuente
            fuente = CreateFont(
                16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, "Courier New"
            );
            SendMessage(areaTexto, WM_SETFONT, (WPARAM)fuente, TRUE);
            
            break;
        }
        
        case WM_SIZE: {
            RECT rectangulo;
            GetClientRect(ventana, &rectangulo);
            SetWindowPos(areaTexto, NULL, 0, 0, rectangulo.right, rectangulo.bottom, SWP_NOZORDER);
            break;
        }
        
        case WM_COMMAND: {
            switch(LOWORD(wp)) {
                case MENU_ABRIR:
                    Abrir(ventana);
                    break;
                    
                case MENU_GUARDAR:
                    Guardar(ventana);
                    break;
                    
                case MENU_GUARDAR_COMO:
                    GuardarComo(ventana);
                    break;
                    
                case MENU_SALIR:
                    PostQuitMessage(0);
                    break;
                    
                case MENU_DESHACER:
                    SendMessage(areaTexto, WM_UNDO, 0, 0);
                    break;
                    
                case MENU_COPIAR:
                    SendMessage(areaTexto, WM_COPY, 0, 0);
                    break;
                    
                case MENU_CORTAR:
                    SendMessage(areaTexto, WM_CUT, 0, 0);
                    break;
                    
                case MENU_PEGAR:
                    SendMessage(areaTexto, WM_PASTE, 0, 0);
                    break;
                    
                case MENU_BUSCAR:
                    Buscar(ventana);
                    break;
                    
                case MENU_INFO:
                    MessageBox(ventana, 
                        "Editor de Texto v1.1\n\n"
                        "Este es un editor simple y sencillo desarrollado por Hanz Chanchavac y Victor Posadas para abrir y editar archivos de texto de los que usted desee.\n\n"
                        " y este fue Creado con el proposito de aprender y tambien como proyecto final del curso de Algoritmos.\n"
                        "Licencia: Han´z company´s y asociados.",
                        "Informacion", 
                        MB_OK | MB_ICONINFORMATION);
                    break;
                    
                case MENU_MANUAL: {
                    int opcion;
                    
                    // Preguntar que quiere abrir
                    opcion = MessageBox(ventana,
                        "Que deseas abrir?\n\n"
                        "SI = Abrir PDF del manual\n"
                        "NO = Abrir repositorio de GitHub\n"
                        "CANCELAR = Cerrar",
                        "Manual de Usuario",
                        MB_YESNOCANCEL | MB_ICONQUESTION);
                    
                    if (opcion == IDYES) {
                        // Abrir PDF (debe estar en la misma carpeta que el .exe)
                        ShellExecute(NULL, "open", "ManualUsuario.pdf", NULL, NULL, SW_SHOWNORMAL);
                    }
                    else if (opcion == IDNO) {
                        // Abrir URL de GitHub en el navegador
                        ShellExecute(NULL, "open", "https://github.com/Stolassxp/Proyecto_final_algoritmos/tree/main/Readme.md", NULL, NULL, SW_SHOWNORMAL);
                    }
                    break;
                }
                    
                case MENU_INTEGRANTES:
                    MessageBox(ventana,
                        "INTEGRANTES DEL GRUPO\n\n"
                        
                        "Nombre: 1. Hanz Alexander Chanchavac Gonzalez"
                        "Carne: 7690-24-20869"
                        
                        "Nombre: 2. Victor Arturo Posadas Agustin"
                        "Carne: 7690-20-500"
                        "Grupo: -\n"
                        "Curso: Algoritmos",
                        "Integrantes",
                        MB_OK | MB_ICONINFORMATION);
                    break;
            }
            break;
        }
        
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        
        default:
            return DefWindowProc(ventana, mensaje, wp, lp);
    }
    return 0;
}

// Funcion para abrir archivos
void Abrir(HWND ventana) {
    OPENFILENAME ofn;
    char nombre[MAX_PATH] = "";
    FILE *archivo;
    char *contenido;
    long tamano;
    
    // Configurar dialogo de abrir
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = ventana;
    ofn.lpstrFile = nombre;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "Archivos de texto\0*.txt\0Archivos C++\0*.cpp\0Archivos Python\0*.py\0Todos los archivos\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    
    // Mostrar dialogo
    if (GetOpenFileName(&ofn)) {
        // Abrir archivo
        archivo = fopen(nombre, "r");
        
        if (archivo == NULL) {
            MessageBox(ventana, "No se pudo abrir el archivo :(", "Error", MB_OK | MB_ICONERROR);
            return;
        }
        
        // Obtener tamano del archivo
        fseek(archivo, 0, SEEK_END);
        tamano = ftell(archivo);
        fseek(archivo, 0, SEEK_SET);
        
        // Reservar memoria para el contenido
        contenido = (char*)malloc(tamano + 1);
        
        if (contenido == NULL) {
            MessageBox(ventana, "No hay suficiente memoria", "Error", MB_OK | MB_ICONERROR);
            fclose(archivo);
            return;
        }
        
        // Leer archivo
        fread(contenido, 1, tamano, archivo);
        contenido[tamano] = '\0';
        fclose(archivo);
        
        // Mostrar contenido
        SetWindowTextA(areaTexto, contenido);
        free(contenido);
        
        // Guardar nombre del archivo
        strcpy(archivoAbierto, nombre);
        
        // Actualizar titulo
        SetWindowTextA(ventanaPrincipal, nombre);
        
        MessageBox(ventana, "Archivo abierto correctamente!", "Exito", MB_OK | MB_ICONINFORMATION);
    }
}

// Funcion para guardar archivo
void Guardar(HWND ventana) {
    FILE *archivo;
    int longitud;
    char *texto;
    
    // Si no hay archivo abierto, usar guardar como
    if (strlen(archivoAbierto) == 0) {
        GuardarComo(ventana);
        return;
    }
    
    // Obtener longitud del texto
    longitud = GetWindowTextLength(areaTexto);
    
    if (longitud == 0) {
        MessageBox(ventana, "No hay nada que guardar", "Aviso", MB_OK | MB_ICONWARNING);
        return;
    }
    
    // Reservar memoria
    texto = (char*)malloc(longitud + 1);
    
    if (texto == NULL) {
        MessageBox(ventana, "No hay suficiente memoria", "Error", MB_OK | MB_ICONERROR);
        return;
    }
    
    // Obtener texto
    GetWindowTextA(areaTexto, texto, longitud + 1);
    
    // Abrir archivo para escribir
    archivo = fopen(archivoAbierto, "w");
    
    if (archivo == NULL) {
        MessageBox(ventana, "No se pudo guardar el archivo", "Error", MB_OK | MB_ICONERROR);
        free(texto);
        return;
    }
    
    // Escribir en archivo
    fprintf(archivo, "%s", texto);
    fclose(archivo);
    free(texto);
    
    MessageBox(ventana, "Archivo guardado exitosamente!", "Exito", MB_OK | MB_ICONINFORMATION);
}

// Funcion para guardar como
void GuardarComo(HWND ventana) {
    OPENFILENAME ofn;
    char nombre[MAX_PATH] = "";
    
    // Configurar dialogo
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = ventana;
    ofn.lpstrFile = nombre;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "Archivos de texto\0*.txt\0Archivos C++\0*.cpp\0Archivos Python\0*.py\0Todos los archivos\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
    
    if (GetSaveFileName(&ofn)) {
        strcpy(archivoAbierto, nombre);
        Guardar(ventana);
    }
}

// Funcion para buscar texto
void Buscar(HWND ventana) {
    char textoBuscar[100];
    char *textoCompleto;
    int longitud;
    char *encontrado;
    int resultado;
    
    // Pedir texto a buscar
    resultado = MessageBox(ventana, 
        "Presiona OK y luego escribe la palabra a buscar\n"
        "(Nota: Esta es una version simple)", 
        "Buscar", 
        MB_OKCANCEL | MB_ICONINFORMATION);
    
    if (resultado != IDOK) {
        return;
    }
    
    // Obtener texto del usuario (version simple con InputBox simulado)
    strcpy(textoBuscar, "");
    
    // Para simplificar, usamos un MessageBox informativo
    MessageBox(ventana,
        "Funcion de busqueda basica:\n\n"
        "Por limitaciones del editor simple,\n"
        "usa Ctrl+F en el area de texto para buscar.",
        "Buscar",
        MB_OK | MB_ICONINFORMATION);
}