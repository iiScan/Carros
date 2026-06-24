#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <time.h>

#define MAX_VEHICULOS 200
#define MAX_CLIENTES  500
#define MAX_VENTAS    1000
#define TAM_STR       60

typedef enum {
    NUEVO = 0,
    USADO = 1
} EstadoVehiculo;

typedef struct {
    int           id;
    char          marca[TAM_STR];
    char          modelo[TAM_STR];
    int           anio;
    char          tipo[TAM_STR];
    float         precio;
    EstadoVehiculo estado;
    int           disponible;
} Vehiculo;

typedef struct {
    int  id;
    char nombre[TAM_STR];
    char cedula[15];
    int  edad;
    char telefono[15];
    char email[TAM_STR];
    int  certificado_votacion;   /* 1 = SI, 0 = NO */
} Cliente;

typedef struct {
    int   id;
    int   id_cliente;
    int   id_vehiculo;
    float precio_final;
    char  vendedor[TAM_STR];
    char  fecha[20];
    char  cedula_cliente[15];
    int   cert_votacion;             /* 1 = SI, 0 = NO */
    int   formulario_transferencia;  /* 1 = SI, 0 = NO */
    int   doc_propiedad;             /* 1 = SI, 0 = NO */
    int   doc_legalizado;            /* 1 = SI, 0 = NO */
    float porcentaje_comision;
} Venta;

void inicializar_sistema(void);

void menu_vehiculos(void);
void menu_clientes(void);
void menu_ventas(void);

void registrar_vehiculo(void);
void listar_vehiculos(void);
void buscar_vehiculos(void);
int  cargar_vehiculos(Vehiculo lista[], int *total);
void guardar_vehiculos(Vehiculo lista[], int total);
void mostrar_vehiculo(const Vehiculo *v);

void registrar_cliente(void);
void listar_clientes(void);
int  buscar_cliente_por_cedula(const char *cedula, Cliente *resultado);
int  cargar_clientes(Cliente lista[], int *total);
void guardar_clientes(Cliente lista[], int total);
void mostrar_cliente(const Cliente *c);

void registrar_venta(void);
void listar_ventas(void);
int  cargar_ventas(Venta lista[], int *total);
void guardar_ventas(Venta lista[], int total);
void mostrar_venta(const Venta *v);

int leer_entero_validado(int min, int max);

#endif