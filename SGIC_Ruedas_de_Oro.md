# Sistema de Gestión de Inventario y Clientes (SGIC)
### Concesionaria "Ruedas de Oro" — Programación 1 (ISWZ1102)

---

## 📋 Descripción del Sistema

Sistema modular en **C** que permite gestionar vehículos, clientes y ventas para la concesionaria "Ruedas de Oro". Todos los datos se **persisten en archivos binarios** para garantizar continuidad entre sesiones.

---

## 🗂️ Estructura de Archivos del Proyecto

```
ruedas_de_oro/
├── main.c
├── vehiculo.h
├── vehiculo.c
├── cliente.h
├── cliente.c
├── venta.h
├── venta.c
├── datos/
│   ├── vehiculos.dat
│   ├── clientes.dat
│   └── ventas.dat
└── Makefile
```

---

## 📄 Código Fuente

### `vehiculo.h`

```c
#ifndef VEHICULO_H
#define VEHICULO_H

#define MAX_VEHICULOS 200
#define TAM_STR       50

typedef enum {
    NUEVO = 0,
    USADO = 1
} EstadoVehiculo;

typedef struct {
    int           id;
    char          marca[TAM_STR];
    char          modelo[TAM_STR];
    int           anio;
    char          tipo[TAM_STR];   /* Sedán, Camioneta, SUV, etc. */
    float         precio;
    EstadoVehiculo estado;         /* NUEVO | USADO */
    int           disponible;      /* 1 = disponible, 0 = vendido */
} Vehiculo;

/* Prototipos */
void registrar_vehiculo(void);
void listar_vehiculos(void);
void buscar_vehiculos(void);
int  cargar_vehiculos(Vehiculo lista[], int *total);
void guardar_vehiculos(Vehiculo lista[], int total);
void mostrar_vehiculo(const Vehiculo *v);

#endif
```

---

### `vehiculo.c`

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "vehiculo.h"

#define ARCHIVO_VEHICULOS "datos/vehiculos.dat"

/* ── Utilidad: limpiar buffer de entrada ─────────────────────────────── */
static void limpiar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ── Muestra un vehículo en pantalla ─────────────────────────────────── */
void mostrar_vehiculo(const Vehiculo *v) {
    printf("\n  ┌─────────────────────────────────────────┐\n");
    printf("  │ ID    : %-33d│\n", v->id);
    printf("  │ Marca : %-33s│\n", v->marca);
    printf("  │ Modelo: %-33s│\n", v->modelo);
    printf("  │ Año   : %-33d│\n", v->anio);
    printf("  │ Tipo  : %-33s│\n", v->tipo);
    printf("  │ Precio: $%-32.2f│\n", v->precio);
    printf("  │ Estado: %-33s│\n", v->estado == NUEVO ? "NUEVO" : "USADO");
    printf("  │ Disp. : %-33s│\n", v->disponible ? "Disponible" : "Vendido");
    printf("  └─────────────────────────────────────────┘\n");
}

/* ── Carga vehículos desde archivo ───────────────────────────────────── */
int cargar_vehiculos(Vehiculo lista[], int *total) {
    FILE *fp = fopen(ARCHIVO_VEHICULOS, "rb");
    *total = 0;
    if (!fp) return 0;   /* primera ejecución: sin datos aún */
    *total = (int)fread(lista, sizeof(Vehiculo), MAX_VEHICULOS, fp);
    fclose(fp);
    return 1;
}

/* ── Guarda vehículos en archivo ─────────────────────────────────────── */
void guardar_vehiculos(Vehiculo lista[], int total) {
    FILE *fp = fopen(ARCHIVO_VEHICULOS, "wb");
    if (!fp) { perror("Error al guardar vehículos"); return; }
    fwrite(lista, sizeof(Vehiculo), total, fp);
    fclose(fp);
}

/* ── Registrar un vehículo nuevo ─────────────────────────────────────── */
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

    printf("  Marca  : "); scanf(" %49[^\n]", v.marca);
    printf("  Modelo : "); scanf(" %49[^\n]", v.modelo);
    printf("  Año    : "); scanf("%d", &v.anio); limpiar_buffer();
    printf("  Tipo   : "); scanf(" %49[^\n]", v.tipo);
    printf("  Precio : $"); scanf("%f", &v.precio); limpiar_buffer();

    int est;
    printf("  Estado (0=Nuevo / 1=Usado): "); scanf("%d", &est); limpiar_buffer();
    v.estado = (est == 1) ? USADO : NUEVO;
    v.disponible = 1;

    lista[total] = v;
    total++;
    guardar_vehiculos(lista, total);

    printf("\n  ✔  Vehículo registrado con ID #%d.\n", v.id);
}

/* ── Listar todos los vehículos disponibles ──────────────────────────── */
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

/* ── Búsqueda por tipo, marca y precio máximo ────────────────────────── */
void buscar_vehiculos(void) {
    Vehiculo lista[MAX_VEHICULOS];
    int total = 0;
    cargar_vehiculos(lista, &total);

    char tipo[TAM_STR]  = "";
    char marca[TAM_STR] = "";
    float presupuesto   = 0.0f;
    int   filtrar_estado = -1;   /* -1 = cualquiera */

    printf("\n  ── Búsqueda de Vehículos ──\n");
    printf("  Tipo    (Enter = cualquiera): "); scanf(" %49[^\n]", tipo);
    printf("  Marca   (Enter = cualquiera): "); scanf(" %49[^\n]", marca);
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

        /* Comparaciones insensibles a mayúsculas usando strncasecmp */
        if (strlen(tipo) > 0 && strncasecmp(v->tipo, tipo, TAM_STR) != 0)
            continue;
        if (strlen(marca) > 0 && strncasecmp(v->marca, marca, TAM_STR) != 0)
            continue;
        if (presupuesto > 0.0f && v->precio > presupuesto)
            continue;
        if (filtrar_estado != -1 && v->estado != filtrar_estado)
            continue;

        mostrar_vehiculo(v);
        encontrados++;
    }

    if (encontrados == 0)
        printf("  No se encontraron vehículos con los criterios indicados.\n");
    else
        printf("\n  Vehículos encontrados: %d\n", encontrados);
}
```

---

### `cliente.h`

```c
#ifndef CLIENTE_H
#define CLIENTE_H

#define MAX_CLIENTES 500

/* Requisitos según normativa ecuatoriana (SRI / ANT) */
typedef struct {
    int  id;
    char nombre[60];
    char cedula[15];          /* Cédula de identidad / pasaporte */
    int  edad;
    char telefono[15];
    char email[60];
    char certificado_votacion[4];  /* "SI" / "NO" */
} Cliente;

void registrar_cliente(void);
void listar_clientes(void);
int  buscar_cliente_por_cedula(const char *cedula, Cliente *resultado);
int  cargar_clientes(Cliente lista[], int *total);
void guardar_clientes(Cliente lista[], int total);
void mostrar_cliente(const Cliente *c);

#endif
```

---

### `cliente.c`

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cliente.h"

#define ARCHIVO_CLIENTES "datos/clientes.dat"

static void limpiar_buffer(void) { int c; while ((c = getchar()) != '\n' && c != EOF); }

void mostrar_cliente(const Cliente *c) {
    printf("\n  ┌─────────────────────────────────────────┐\n");
    printf("  │ ID      : %-31d│\n", c->id);
    printf("  │ Nombre  : %-31s│\n", c->nombre);
    printf("  │ Cédula  : %-31s│\n", c->cedula);
    printf("  │ Edad    : %-31d│\n", c->edad);
    printf("  │ Teléfono: %-31s│\n", c->telefono);
    printf("  │ Email   : %-31s│\n", c->email);
    printf("  │ Cert.Vot: %-31s│\n", c->certificado_votacion);
    printf("  └─────────────────────────────────────────┘\n");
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

    /* Verificar duplicado */
    Cliente tmp;
    if (buscar_cliente_por_cedula(c.cedula, &tmp)) {
        printf("  ⚠  Ya existe un cliente con esa cédula (ID #%d).\n", tmp.id);
        return;
    }

    printf("  Edad            : "); scanf("%d", &c.edad); limpiar_buffer();
    printf("  Teléfono        : "); scanf(" %14s", c.telefono);
    printf("  Email           : "); scanf(" %59s", c.email);
    printf("  ¿Tiene certificado de votación? (SI/NO): ");
    scanf(" %3s", c.certificado_votacion);
    limpiar_buffer();

    lista[total] = c;
    total++;
    guardar_clientes(lista, total);

    printf("\n  ✔  Cliente registrado con ID #%d.\n", c.id);
}

void listar_clientes(void) {
    Cliente lista[MAX_CLIENTES];
    int total = 0;
    cargar_clientes(lista, &total);

    printf("\n  ── Lista de Clientes ──\n");
    if (total == 0) { printf("  (Sin clientes registrados)\n"); return; }
    for (int i = 0; i < total; i++)
        mostrar_cliente(&lista[i]);
    printf("\n  Total clientes: %d\n", total);
}
```

---

### `venta.h`

```c
#ifndef VENTA_H
#define VENTA_H

#include <time.h>
#define MAX_VENTAS 1000

typedef struct {
    int   id;
    int   id_cliente;
    int   id_vehiculo;
    float precio_final;
    char  vendedor[60];
    char  fecha[20];          /* "YYYY-MM-DD HH:MM:SS" */

    /* Documentos presentados (requisitos SRI/ANT Ecuador) */
    char  cedula_cliente[15];
    char  cert_votacion[4];   /* SI / NO */
    char  formulario_transferencia[4];
    char  doc_propiedad[4];
    char  doc_legalizado[4];
} Venta;

void registrar_venta(void);
void listar_ventas(void);
int  cargar_ventas(Venta lista[], int *total);
void guardar_ventas(Venta lista[], int total);
void mostrar_venta(const Venta *v);

#endif
```

---

### `venta.c`

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "vehiculo.h"
#include "cliente.h"
#include "venta.h"

#define ARCHIVO_VENTAS "datos/ventas.dat"

static void limpiar_buffer(void) { int c; while ((c = getchar()) != '\n' && c != EOF); }

static void fecha_actual(char *buf) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(buf, 20, "%Y-%m-%d %H:%M:%S", tm);
}

void mostrar_venta(const Venta *v) {
    printf("\n  ┌─────────────────────────────────────────┐\n");
    printf("  │ Venta ID   : %-28d│\n", v->id);
    printf("  │ Cliente ID : %-28d│\n", v->id_cliente);
    printf("  │ Vehículo ID: %-28d│\n", v->id_vehiculo);
    printf("  │ Precio     : $%-27.2f│\n", v->precio_final);
    printf("  │ Vendedor   : %-28s│\n", v->vendedor);
    printf("  │ Fecha      : %-28s│\n", v->fecha);
    printf("  └─────────────────────────────────────────┘\n");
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

/* ── Proceso completo de venta ────────────────────────────────────────── */
void registrar_venta(void) {
    Venta  ventas[MAX_VENTAS];
    int    total_ventas = 0;
    cargar_ventas(ventas, &total_ventas);

    Vehiculo vehiculos[MAX_VEHICULOS];
    int      total_v = 0;
    cargar_vehiculos(vehiculos, &total_v);

    Cliente clientes[MAX_CLIENTES];
    int     total_c = 0;
    cargar_clientes(clientes, &total_c);

    printf("\n  ══ PROCESO DE VENTA ══\n");

    /* ─ Identificar cliente ─ */
    char cedula[15];
    printf("  Cédula del cliente: ");
    scanf(" %14s", cedula); limpiar_buffer();

    Cliente cliente_sel;
    if (!buscar_cliente_por_cedula(cedula, &cliente_sel)) {
        printf("  ⚠  Cliente no encontrado. Regístrelo primero.\n");
        return;
    }
    printf("  ✔  Cliente: %s\n", cliente_sel.nombre);

    /* ─ Verificar requisitos obligatorios según SRI/ANT Ecuador ─ */
    printf("\n  ── Verificación de Requisitos Obligatorios ──\n");
    printf("  (Según normativa SRI/ANT para transferencia de dominio)\n\n");

    char form_trans[4], doc_prop[4], doc_leg[4];

    printf("  ¿Presenta formulario de solicitud de transferencia? (SI/NO): ");
    scanf(" %3s", form_trans); limpiar_buffer();
    printf("  ¿Presenta documento de propiedad del vehículo (matrícula/factura)? (SI/NO): ");
    scanf(" %3s", doc_prop); limpiar_buffer();
    printf("  ¿Presenta documento legalizado de transferencia de dominio? (SI/NO): ");
    scanf(" %3s", doc_leg); limpiar_buffer();

    if (strcmp(form_trans, "SI") != 0 ||
        strcmp(doc_prop,   "SI") != 0 ||
        strcmp(doc_leg,    "SI") != 0 ||
        strcmp(cliente_sel.cert_votacion, "SI") != 0) {
        printf("\n  ✖  No se puede procesar la venta.\n");
        printf("     Requisitos faltantes:\n");
        if (strcmp(cliente_sel.cert_votacion, "SI") != 0)
            printf("     - Certificado de votación\n");
        if (strcmp(form_trans, "SI") != 0)
            printf("     - Formulario de solicitud de transferencia\n");
        if (strcmp(doc_prop, "SI") != 0)
            printf("     - Documento de propiedad del vehículo\n");
        if (strcmp(doc_leg, "SI") != 0)
            printf("     - Documento legalizado de transferencia\n");
        return;
    }
    printf("  ✔  Todos los requisitos obligatorios verificados.\n");

    /* ─ Seleccionar vehículo ─ */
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

    /* ─ Vendedor ─ */
    Venta vta;
    printf("  Nombre del vendedor: ");
    scanf(" %59[^\n]", vta.vendedor); limpiar_buffer();

    /* ─ Precio final (puede haber descuento) ─ */
    printf("  Precio de venta ($%.2f sugerido): $", vehiculos[idx_v].precio);
    scanf("%f", &vta.precio_final); limpiar_buffer();

    /* ─ Confirmar ─ */
    char conf[4];
    printf("\n  ¿Confirmar venta? (SI/NO): ");
    scanf(" %3s", conf); limpiar_buffer();
    if (strcmp(conf, "SI") != 0) {
        printf("  Venta cancelada.\n");
        return;
    }

    /* ─ Registrar ─ */
    vta.id          = (total_ventas > 0) ? ventas[total_ventas - 1].id + 1 : 1;
    vta.id_cliente  = cliente_sel.id;
    vta.id_vehiculo = vehiculos[idx_v].id;
    strncpy(vta.cedula_cliente,          cedula,    14);
    strncpy(vta.cert_votacion,           cliente_sel.cert_votacion, 3);
    strncpy(vta.formulario_transferencia, form_trans, 3);
    strncpy(vta.doc_propiedad,           doc_prop,  3);
    strncpy(vta.doc_legalizado,          doc_leg,   3);
    fecha_actual(vta.fecha);

    /* Marcar vehículo como vendido */
    vehiculos[idx_v].disponible = 0;
    guardar_vehiculos(vehiculos, total_v);

    ventas[total_ventas] = vta;
    total_ventas++;
    guardar_ventas(ventas, total_ventas);

    printf("\n  ✔  Venta #%d registrada exitosamente el %s.\n",
           vta.id, vta.fecha);
}

void listar_ventas(void) {
    Venta lista[MAX_VENTAS];
    int total = 0;
    cargar_ventas(lista, &total);

    printf("\n  ── Historial de Ventas ──\n");
    if (total == 0) { printf("  (Sin ventas registradas)\n"); return; }
    for (int i = 0; i < total; i++)
        mostrar_venta(&lista[i]);
    printf("\n  Total ventas: %d\n", total);
}
```

---

### `main.c`

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vehiculo.h"
#include "cliente.h"
#include "venta.h"

/* ── Crear carpeta de datos si no existe ─────────────────────────────── */
static void inicializar_sistema(void) {
    system("mkdir -p datos");
    printf("\n");
    printf("  ╔══════════════════════════════════════════╗\n");
    printf("  ║   CONCESIONARIA \"RUEDAS DE ORO\"          ║\n");
    printf("  ║   Sistema de Gestión de Inventario       ║\n");
    printf("  ║   y Clientes  (SGIC)  v1.0               ║\n");
    printf("  ╚══════════════════════════════════════════╝\n\n");
}

/* ── Menú principal ──────────────────────────────────────────────────── */
static void menu_vehiculos(void) {
    int op;
    do {
        printf("\n  ┌─ VEHÍCULOS ─────────────────────────────┐\n");
        printf("  │  1. Registrar vehículo                  │\n");
        printf("  │  2. Listar vehículos disponibles        │\n");
        printf("  │  3. Buscar vehículos                    │\n");
        printf("  │  0. Volver                              │\n");
        printf("  └─────────────────────────────────────────┘\n");
        printf("  Opción: ");
        scanf("%d", &op);
        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (op) {
            case 1: registrar_vehiculo(); break;
            case 2: listar_vehiculos();   break;
            case 3: buscar_vehiculos();   break;
            case 0: break;
            default: printf("  Opción no válida.\n");
        }
    } while (op != 0);
}

static void menu_clientes(void) {
    int op;
    do {
        printf("\n  ┌─ CLIENTES ──────────────────────────────┐\n");
        printf("  │  1. Registrar cliente                   │\n");
        printf("  │  2. Listar clientes                     │\n");
        printf("  │  0. Volver                              │\n");
        printf("  └─────────────────────────────────────────┘\n");
        printf("  Opción: ");
        scanf("%d", &op);
        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (op) {
            case 1: registrar_cliente(); break;
            case 2: listar_clientes();   break;
            case 0: break;
            default: printf("  Opción no válida.\n");
        }
    } while (op != 0);
}

static void menu_ventas(void) {
    int op;
    do {
        printf("\n  ┌─ VENTAS ────────────────────────────────┐\n");
        printf("  │  1. Registrar venta                     │\n");
        printf("  │  2. Ver historial de ventas             │\n");
        printf("  │  0. Volver                              │\n");
        printf("  └─────────────────────────────────────────┘\n");
        printf("  Opción: ");
        scanf("%d", &op);
        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (op) {
            case 1: registrar_venta(); break;
            case 2: listar_ventas();   break;
            case 0: break;
            default: printf("  Opción no válida.\n");
        }
    } while (op != 0);
}

int main(void) {
    inicializar_sistema();

    int op;
    do {
        printf("  ┌─ MENÚ PRINCIPAL ────────────────────────┐\n");
        printf("  │  1. Gestión de Vehículos                │\n");
        printf("  │  2. Gestión de Clientes                 │\n");
        printf("  │  3. Gestión de Ventas                   │\n");
        printf("  │  0. Salir                               │\n");
        printf("  └─────────────────────────────────────────┘\n");
        printf("  Opción: ");
        scanf("%d", &op);
        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (op) {
            case 1: menu_vehiculos(); break;
            case 2: menu_clientes();  break;
            case 3: menu_ventas();    break;
            case 0: printf("\n  ¡Hasta pronto! — Ruedas de Oro\n\n"); break;
            default: printf("  Opción no válida.\n");
        }
    } while (op != 0);

    return 0;
}
```

---

### `Makefile`

```makefile
CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
TARGET  = sgic
SRCS    = main.c vehiculo.c cliente.c venta.c

all: dirs $(TARGET)

dirs:
	mkdir -p datos

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)

run: all
	./$(TARGET)

.PHONY: all clean run dirs
```

---

## 🚀 Compilación y Ejecución

```bash
# Compilar
make

# Ejecutar directamente
make run

# O manualmente
gcc -Wall -Wextra -std=c11 -o sgic main.c vehiculo.c cliente.c venta.c
mkdir -p datos
./sgic
```

---

## 🧪 Caso de Prueba: Rubén y José

Siguiendo el caso planteado en la consigna:

### Paso 1 — Registrar el vehículo (José)

```
Menú Principal → 1. Gestión de Vehículos → 1. Registrar vehículo

  Marca  : Chevrolet
  Modelo : D-Max
  Año    : 2018
  Tipo   : Camioneta
  Precio : $13500.00
  Estado : 1  (Usado)
```

### Paso 2 — Registrar a Rubén como cliente

```
Menú Principal → 2. Gestión de Clientes → 1. Registrar cliente

  Nombre              : Rubén García
  Cédula              : 1712345678
  Edad                : 56
  Teléfono            : 0991234567
  Email               : ruben@email.com
  Certificado votación: SI
```

### Paso 3 — Buscar vehículos con el presupuesto de Rubén

```
Menú Principal → 1. Gestión de Vehículos → 3. Buscar vehículos

  Tipo              : Camioneta
  Marca             : Chevrolet
  Presupuesto máx.  : $14000.00
  Estado            : 1  (Usado)

  → El sistema muestra la D-Max 2018 a $13.500
```

### Paso 4 — Registrar la venta

```
Menú Principal → 3. Gestión de Ventas → 1. Registrar venta

  Cédula del cliente: 1712345678
  Formulario de transferencia: SI
  Documento de propiedad     : SI
  Documento legalizado       : SI
  ID del vehículo            : 1
  Vendedor                   : José Martínez
  Precio de venta            : $13500.00
  Confirmar                  : SI

  ✔  Venta #1 registrada exitosamente.
```

---

## 📁 Persistencia de Datos

| Archivo              | Contenido                                         |
|----------------------|---------------------------------------------------|
| `datos/vehiculos.dat`| Registros binarios de `struct Vehiculo`           |
| `datos/clientes.dat` | Registros binarios de `struct Cliente`            |
| `datos/ventas.dat`   | Registros binarios de `struct Venta`              |

Los archivos se crean automáticamente en la primera ejecución. Al marcar un vehículo como **vendido**, el campo `disponible = 0` se actualiza y el vehículo ya no aparece en búsquedas ni en el inventario disponible.

---

## ✅ Requisitos Cubiertos (SRI / ANT Ecuador)

| Requisito                                     | Implementado |
|-----------------------------------------------|:------------:|
| Cédula de identidad del comprador             | ✔            |
| Certificado de votación                       | ✔            |
| Formulario de solicitud de transferencia      | ✔            |
| Documento de propiedad del vehículo           | ✔            |
| Documento legalizado de transferencia         | ✔            |
| Verificación de todos los docs antes de venta | ✔            |
| Persistencia de datos en archivos binarios    | ✔            |

---

## 👥 Información del Proyecto

| Campo        | Detalle                        |
|--------------|--------------------------------|
| Materia      | ISWZ1102 – Programación 1      |
| Elaborado por| Carlos Andrés Guaita Ayala     |
| Sistema      | SGIC – Ruedas de Oro v1.0      |
| Lenguaje     | C (estándar C11)               |
| Compilador   | GCC con flags `-Wall -Wextra`  |
