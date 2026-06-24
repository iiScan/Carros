#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "Funciones.h"

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#include <sys/types.h>
#define MKDIR(path) mkdir(path, 0755)
#endif

#define ARCHIVO_VEHICULOS "datos/vehiculos.dat"
#define ARCHIVO_CLIENTES  "datos/clientes.dat"
#define ARCHIVO_VENTAS    "datos/ventas.dat"

static void limpiar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void fecha_actual(char *buf) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf, 20, "%Y-%m-%d %H:%M:%S", tm_info);
}

static int comparar_insensible(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 1;
        a++;
        b++;
    }
    return *a != *b;
}

static void trim(char *s) {
    if (!s) return;
    char *start = s;
    while (*start && isspace((unsigned char)*start)) start++;
    size_t len = strlen(start);
    memmove(s, start, len + 1);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
}

static int es_si(const char *s) {
    return s != NULL && comparar_insensible(s, "SI") == 0;
}

static void normalizar_si_no(char *s) {
    if (!s) return;
    trim(s);
    if (comparar_insensible(s, "SI") == 0) {
        strcpy(s, "SI");
    } else {
        strcpy(s, "NO");
    }
}

static int leer_si_no(void) {
    char respuesta[16];
    while (1) {
        scanf(" %15s", respuesta);
        limpiar_buffer();
        trim(respuesta);
        if (comparar_insensible(respuesta, "SI") == 0) return 1;
        if (comparar_insensible(respuesta, "NO") == 0) return 0;
        printf("  Respuesta inválida. Escriba SI o NO: ");
    }
}

static const char *si_no(int valor) {
    return valor ? "SI" : "NO";
}

void inicializar_sistema(void) {
    MKDIR("datos");
    printf("\n");
    printf("  +-------------------------------------------------------+\n");
    printf("  | CONCESIONARIA RUEDAS DE ORO - SGIC v1.0              |\n");
    printf("  +-------------------------------------------------------+\n\n");
}

int cargar_vehiculos(Vehiculo lista[], int *total) {
    FILE *fp = fopen(ARCHIVO_VEHICULOS, "rb");
    *total = 0;
    if (!fp) return 0;
    *total = (int)fread(lista, sizeof(Vehiculo), MAX_VEHICULOS, fp);
    fclose(fp);
    return 1;
}

void guardar_vehiculos(Vehiculo lista[], int total) {
    FILE *fp = fopen(ARCHIVO_VEHICULOS, "wb");
    if (!fp) { perror("Error al guardar vehículos"); return; }
    fwrite(lista, sizeof(Vehiculo), total, fp);
    fclose(fp);
}

void mostrar_vehiculo(const Vehiculo *v) {
    printf("  +----------------------------------------------------------------------------------+\n");
    printf("  | ID | Marca       | Modelo      | Año  | Tipo      | Precio    | Estado | Disp.  |\n");
    printf("  +----------------------------------------------------------------------------------+\n");
    printf("  | %2d | %-11.11s | %-11.11s | %4d | %-9.9s | $%8.2f | %-6s | %-6s |\n",
           v->id,
           v->marca,
           v->modelo,
           v->anio,
           v->tipo,
           v->precio,
           v->estado == NUEVO ? "NUEVO" : "USADO",
           v->disponible ? "Disp." : "Vendido");
    printf("  +----------------------------------------------------------------------------------+\n");
}

void registrar_vehiculo(void) {
    Vehiculo lista[MAX_VEHICULOS];
    int total = 0;
    cargar_vehiculos(lista, &total);

    if (total >= MAX_VEHICULOS) {
        printf("  ⚠  Inventario lleno. Capacidad máxima: %d vehículos.\n", MAX_VEHICULOS);
        return;
    }

    Vehiculo v;
    v.id = (total > 0) ? lista[total - 1].id + 1 : 1;

    printf("\n  ── Registro de Vehículo ──\n");
    printf("  Marca  : "); scanf(" %59[^\n]", v.marca);
    printf("  Modelo : "); scanf(" %59[^\n]", v.modelo);
    printf("  Año    : "); scanf("%d", &v.anio); limpiar_buffer();
    printf("  Tipo   : "); scanf(" %59[^\n]", v.tipo);
    printf("  Precio : $"); scanf("%f", &v.precio); limpiar_buffer();

    int est;
    printf("  Estado (0=Nuevo / 1=Usado): "); scanf("%d", &est); limpiar_buffer();
    v.estado = (est == 1) ? USADO : NUEVO;
    v.disponible = 1;

    lista[total++] = v;
    guardar_vehiculos(lista, total);

    printf("\n  ✔  Vehículo registrado con ID #%d.\n", v.id);
}

void listar_vehiculos(void) {
    Vehiculo lista[MAX_VEHICULOS];
    int total = 0;
    cargar_vehiculos(lista, &total);

    printf("\n  ── Inventario de Vehículos Disponibles ──\n");
    int encontrados = 0;
    for (int i = 0; i < total; i++) {
        if (lista[i].disponible) {
            mostrar_vehiculo(&lista[i]);
            encontrados++;
        }
    }

    if (encontrados == 0)
        printf("  (Sin vehículos disponibles en este momento)\n");
    else
        printf("\n  Total disponibles: %d\n", encontrados);
}

void buscar_vehiculos(void) {
    Vehiculo lista[MAX_VEHICULOS];
    int total = 0;
    cargar_vehiculos(lista, &total);

    char tipo[TAM_STR]  = "";
    char marca[TAM_STR] = "";
    float presupuesto   = 0.0f;
    int   filtrar_estado = -1;

    printf("\n  ── Búsqueda de Vehículos ──\n");
    printf("  Tipo    (Enter = cualquiera): "); scanf(" %59[^\n]", tipo);
    printf("  Marca   (Enter = cualquiera): "); scanf(" %59[^\n]", marca);
    printf("  Presupuesto máximo ($0 = sin límite): $"); scanf("%f", &presupuesto); limpiar_buffer();

    int est;
    printf("  Estado (0=Nuevo / 1=Usado / 2=Cualquiera): "); scanf("%d", &est); limpiar_buffer();
    if (est == 0) filtrar_estado = NUEVO;
    else if (est == 1) filtrar_estado = USADO;

    printf("\n  ── Resultados ──\n");
    int encontrados = 0;

    for (int i = 0; i < total; i++) {
        Vehiculo *v = &lista[i];
        if (!v->disponible) continue;
        if (tipo[0] && comparar_insensible(v->tipo, tipo)) continue;
        if (marca[0] && comparar_insensible(v->marca, marca)) continue;
        if (presupuesto > 0.0f && v->precio > presupuesto) continue;
        if (filtrar_estado != -1 && v->estado != filtrar_estado) continue;

        mostrar_vehiculo(v);
        encontrados++;
    }

    if (encontrados == 0)
        printf("  No se encontraron vehículos con los criterios indicados.\n");
    else
        printf("\n  Vehículos encontrados: %d\n", encontrados);
}

int cargar_clientes(Cliente lista[], int *total) {
    FILE *fp = fopen(ARCHIVO_CLIENTES, "rb");
    *total = 0;
    if (!fp) return 0;
    *total = (int)fread(lista, sizeof(Cliente), MAX_CLIENTES, fp);
    fclose(fp);
    return 1;
}

void guardar_clientes(Cliente lista[], int total) {
    FILE *fp = fopen(ARCHIVO_CLIENTES, "wb");
    if (!fp) { perror("Error al guardar clientes"); return; }
    fwrite(lista, sizeof(Cliente), total, fp);
    fclose(fp);
}

void mostrar_cliente(const Cliente *c) {
    printf("  +----------------------------------------------------------------------------+\n");
    printf("  | ID | Nombre       | Cédula        | Edad | Teléfono     | Votación |      |\n");
    printf("  +----------------------------------------------------------------------------+\n");
    printf("  | %2d | %-12.12s | %-12.12s | %4d | %-12.12s | %-7.7s |      |\n",
           c->id,
           c->nombre,
           c->cedula,
           c->edad,
           c->telefono,
           si_no(c->certificado_votacion));
    printf("  +----------------------------------------------------------------------------+\n");
}

int buscar_cliente_por_cedula(const char *cedula, Cliente *resultado) {
    Cliente lista[MAX_CLIENTES];
    int total = 0;
    cargar_clientes(lista, &total);
    for (int i = 0; i < total; i++) {
        if (strcmp(lista[i].cedula, cedula) == 0) {
            *resultado = lista[i];
            return 1;
        }
    }
    return 0;
}

void registrar_cliente(void) {
    Cliente lista[MAX_CLIENTES];
    int total = 0;
    cargar_clientes(lista, &total);

    if (total >= MAX_CLIENTES) {
        printf("  ⚠  Base de clientes llena.\n");
        return;
    }

    Cliente c;
    c.id = (total > 0) ? lista[total - 1].id + 1 : 1;

    printf("\n  ── Registro de Cliente ──\n");
    printf("  Nombre completo : "); scanf(" %59[^\n]", c.nombre);
    printf("  Cédula / Pasaporte: "); scanf(" %14s", c.cedula);

    Cliente tmp;
    if (buscar_cliente_por_cedula(c.cedula, &tmp)) {
        printf("  ⚠  Ya existe un cliente con esa cédula (ID #%d).\n", tmp.id);
        return;
    }

    printf("  Edad            : "); scanf("%d", &c.edad); limpiar_buffer();
    printf("  Teléfono        : "); scanf(" %14s", c.telefono);
    printf("  Email           : "); scanf(" %59s", c.email);
    printf("  ¿Tiene certificado de votación? (SI/NO): ");
    c.certificado_votacion = leer_si_no();

    lista[total++] = c;
    guardar_clientes(lista, total);

    printf("\n  ✔  Cliente registrado con ID #%d.\n", c.id);
}

void listar_clientes(void) {
    Cliente lista[MAX_CLIENTES];
    int total = 0;
    cargar_clientes(lista, &total);

    printf("\n  ── Lista de Clientes ──\n");
    if (total == 0) {
        printf("  (Sin clientes registrados)\n");
        return;
    }
    for (int i = 0; i < total; i++)
        mostrar_cliente(&lista[i]);
    printf("\n  Total clientes: %d\n", total);
}

int cargar_ventas(Venta lista[], int *total) {
    FILE *fp = fopen(ARCHIVO_VENTAS, "rb");
    *total = 0;
    if (!fp) return 0;
    *total = (int)fread(lista, sizeof(Venta), MAX_VENTAS, fp);
    fclose(fp);
    return 1;
}

void guardar_ventas(Venta lista[], int total) {
    FILE *fp = fopen(ARCHIVO_VENTAS, "wb");
    if (!fp) { perror("Error al guardar ventas"); return; }
    fwrite(lista, sizeof(Venta), total, fp);
    fclose(fp);
}

static float calcular_porcentaje_comision(float precio) {
    if (precio > 100000.0f) return 1.0f;
    if (precio > 50000.0f)  return 2.0f;
    if (precio > 20000.0f)  return 3.0f;
    if (precio > 10000.0f)  return 4.0f;
    return 5.0f;
}

void mostrar_venta(const Venta *v) {
    float ganancia = v->precio_final * v->porcentaje_comision / 100.0f;

    printf("  +---------------------------------------------------------------------------------------------------------------------+\n");
    printf("  | ID | Cliente | Vehículo | Precio    | Asesor        | Comisión | Ganancia   | Fecha              |\n");
    printf("  +---------------------------------------------------------------------------------------------------------------------+\n");
    printf("  | %2d | %7d | %8d | $%8.2f | %-13.13s | %7.2f%% | $%9.2f | %-19.19s |\n",
           v->id,
           v->id_cliente,
           v->id_vehiculo,
           v->precio_final,
           v->vendedor,
           v->porcentaje_comision,
           ganancia,
           v->fecha);
    printf("  +---------------------------------------------------------------------------------------------------------------------+\n");
}

void registrar_venta(void) {
    Venta ventas[MAX_VENTAS];
    int total_ventas = 0;
    cargar_ventas(ventas, &total_ventas);

    Vehiculo vehiculos[MAX_VEHICULOS];
    int total_v = 0;
    cargar_vehiculos(vehiculos, &total_v);

    Cliente clientes[MAX_CLIENTES];
    int total_c = 0;
    cargar_clientes(clientes, &total_c);

    printf("\n  ══ PROCESO DE VENTA ══\n");

    char cedula[15];
    printf("  Cédula del cliente: ");
    scanf(" %14s", cedula); limpiar_buffer();

    Cliente cliente_sel;
    if (!buscar_cliente_por_cedula(cedula, &cliente_sel)) {
        printf("  ⚠  Cliente no encontrado. Regístrelo primero.\n");
        return;
    }
    printf("  ✔  Cliente: %s\n", cliente_sel.nombre);

    printf("\n  ── Verificación de Requisitos Obligatorios ──\n");
    printf("  (Según normativa SRI/ANT para transferencia de dominio)\n\n");

    int form_trans, doc_prop, doc_leg;
    printf("  ¿Presenta formulario de solicitud de transferencia? (SI/NO): ");
    form_trans = leer_si_no();

    printf("  ¿Presenta documento de propiedad del vehículo? (SI/NO): ");
    doc_prop = leer_si_no();

    printf("  ¿Presenta documento legalizado de transferencia? (SI/NO): ");
    doc_leg = leer_si_no();

    if (!form_trans ||
        !doc_prop ||
        !doc_leg ||
        !cliente_sel.certificado_votacion) {
        printf("\n  ✖  No se puede procesar la venta.\n");
        if (!cliente_sel.certificado_votacion)
            printf("     - Certificado de votación\n");
        if (!form_trans)
            printf("     - Formulario de solicitud de transferencia\n");
        if (!doc_prop)
            printf("     - Documento de propiedad del vehículo\n");
        if (!doc_leg)
            printf("     - Documento legalizado de transferencia\n");
        return;
    }
    printf("  ✔  Todos los requisitos obligatorios verificados.\n");

    int id_v;
    printf("\n  ID del vehículo a vender: ");
    scanf("%d", &id_v); limpiar_buffer();

    int idx_v = -1;
    for (int i = 0; i < total_v; i++) {
        if (vehiculos[i].id == id_v && vehiculos[i].disponible) {
            idx_v = i;
            break;
        }
    }
    if (idx_v == -1) {
        printf("  ⚠  Vehículo no encontrado o no disponible.\n");
        return;
    }
    mostrar_vehiculo(&vehiculos[idx_v]);

    Venta vta;
    printf("  Nombre del vendedor: "); scanf(" %59[^\n]", vta.vendedor); limpiar_buffer();
    printf("  Precio de venta ($%.2f sugerido): $", vehiculos[idx_v].precio);
    scanf("%f", &vta.precio_final); limpiar_buffer();

    vta.porcentaje_comision = calcular_porcentaje_comision(vta.precio_final);

    int confirm;
    printf("\n  ¿Confirmar venta? (SI/NO): ");
    confirm = leer_si_no();
    if (!confirm) {
        printf("  Venta cancelada.\n");
        return;
    }

    vta.id          = (total_ventas > 0) ? ventas[total_ventas - 1].id + 1 : 1;
    vta.id_cliente  = cliente_sel.id;
    vta.id_vehiculo = vehiculos[idx_v].id;
    strncpy(vta.cedula_cliente, cedula, sizeof(vta.cedula_cliente) - 1);
    vta.cedula_cliente[sizeof(vta.cedula_cliente) - 1] = '\0';
    vta.cert_votacion = cliente_sel.certificado_votacion;
    vta.formulario_transferencia = form_trans;
    vta.doc_propiedad = doc_prop;
    vta.doc_legalizado = doc_leg;
    fecha_actual(vta.fecha);

    vehiculos[idx_v].disponible = 0;
    guardar_vehiculos(vehiculos, total_v);

    ventas[total_ventas++] = vta;
    guardar_ventas(ventas, total_ventas);

    printf("\n  ✔  Venta #%d registrada exitosamente el %s.\n", vta.id, vta.fecha);
    printf("  ✔  Asesor: %s | Comisión: %.2f%%\n", vta.vendedor, vta.porcentaje_comision);
}

void listar_ventas(void) {
    Venta lista[MAX_VENTAS];
    int total = 0;
    cargar_ventas(lista, &total);

    printf("\n  ── Historial de Ventas ──\n");
    if (total == 0) {
        printf("  (Sin ventas registradas)\n");
        return;
    }
    for (int i = 0; i < total; i++)
        mostrar_venta(&lista[i]);
    printf("\n  Total ventas: %d\n", total);
}

/* Lee un entero desde stdin validando que sea numérico y esté en el rango [min,max].
   Si max < min se considera sin tope superior. No acepta letras ni negativos fuera de rango. */
int leer_entero_validado(int min, int max) {
    char buf[64];
    char *endptr;
    long val;

    while (1) {
        if (!fgets(buf, sizeof(buf), stdin)) {
            clearerr(stdin);
            printf("  Entrada inválida. Intente de nuevo: ");
            continue;
        }
        trim(buf);
        if (buf[0] == '\0') {
            printf("  Entrada vacía. Intente de nuevo: ");
            continue;
        }
        val = strtol(buf, &endptr, 10);
        if (*endptr != '\0') {
            printf("  Entrada inválida. Ingrese un número entero: ");
            continue;
        }
        if (val < min) {
            printf("  Valor inválido. Debe ser >= %d: ", min);
            continue;
        }
        if (max >= min && val > max) {
            printf("  Valor inválido. Debe ser entre %d y %d: ", min, max);
            continue;
        }
        return (int)val;
    }
}

void menu_vehiculos(void) {
    int op;
    do {
        printf("\n  +---------------- VEHÍCULOS ----------------+\n");
        printf("  | 1 Registrar vehículo                      |\n");
        printf("  | 2 Listar vehículos disponibles            |\n");
        printf("  | 3 Buscar vehículos                        |\n");
        printf("  | 0 Volver                                  |\n");
        printf("  +-------------------------------------------+\n");
        printf("  Opción: ");
        op = leer_entero_validado(0, 3);
        switch (op) {
            case 1: registrar_vehiculo(); break;
            case 2: listar_vehiculos();   break;
            case 3: buscar_vehiculos();   break;
            case 0: break;
            default: printf("  Opción no válida.\n");
        }
    } while (op != 0);
}

void menu_clientes(void) {
    int op;
    do {
        printf("\n  +---------------- CLIENTES -----------------+\n");
        printf("  | 1 Registrar cliente                       |\n");
        printf("  | 2 Listar clientes                         |\n");
        printf("  | 0 Volver                                  |\n");
        printf("  +-------------------------------------------+\n");
        printf("  Opción: ");
        op = leer_entero_validado(0, 2);
        switch (op) {
            case 1: registrar_cliente(); break;
            case 2: listar_clientes();   break;
            case 0: break;
            default: printf("  Opción no válida.\n");
        }
    } while (op != 0);
}

void menu_ventas(void) {
    int op;
    do {
        printf("\n  +---------------- VENTAS -------------------+\n");
        printf("  | 1 Registrar venta                         |\n");
        printf("  | 2 Ver historial de ventas                 |\n");
        printf("  | 0 Volver                                  |\n");
        printf("  +-------------------------------------------+\n");
        printf("  Opción: ");
        op = leer_entero_validado(0, 2);
        switch (op) {
            case 1: registrar_venta(); break;
            case 2: listar_ventas();   break;
            case 0: break;
            default: printf("  Opción no válida.\n");
        }
    } while (op != 0);
}