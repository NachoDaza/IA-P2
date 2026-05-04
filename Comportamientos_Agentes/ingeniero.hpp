#ifndef COMPORTAMIENTOINGENIERO_H
#define COMPORTAMIENTOINGENIERO_H

#include <chrono>
#include <list>
#include <map>
#include <set>  
#include <thread>
#include <time.h>
#include <vector>
#include "comportamientos/comportamiento.hpp"

// =========================================================================
// DOCUMENTACIÓN PARA ESTUDIANTES
// =========================================================================
/*
 * CLASE: ComportamientoTecnico
 * 
 * DESCRIPCIÓN:
 * Esta clase implementa el comportamiento del agente Técnico en el mundo Belkan.
 * El técnico colabora con el ingeniero para resolver el problema de instalación de tuberías
 */

// Struct para representar un estado en nivel 2 del ingeniero
// Un estado consta de Ubicacion y zapatillas
struct EstadoI{
  ubicacion site;
  bool zapatillas;

  bool operator==(const EstadoI &st) const{
    return site == st.site && zapatillas == st.zapatillas;
  }
  bool operator<(const EstadoI &st) const {
   if (site.f != st.site.f) return site.f < st.site.f;
   if (site.c != st.site.c) return site.c < st.site.c;
   if (site.brujula != st.site.brujula) return site.brujula < st.site.brujula;
   return zapatillas < st.zapatillas;
  }
};

// Sturct para representar el nodo en el nivel 2 del ingeniero
// Un nodo contiene un EstadoI (struct) y lista de acciones
struct NodoI{
  EstadoI estado;
  list<Action> secuencia;                       // Almacena acciones realizadas desde el estado inicial

  bool operator==(const NodoI &node) const{
    return estado == node.estado;
  }
};

// Sturct para representar el EstadoTuberiaI en el nivel 4
// Un estado contiene la fila, la columna y la altura (o cota) de la casilla
struct EstadoTuberiaI {
  int f;
  int c;
  int altura;

  bool operator==(const EstadoTuberiaI &other) const {
    return f == other.f && c == other.c && altura == other.altura;
  }
  bool operator<(const EstadoTuberiaI &other) const {
    if (f != other.f) return f < other.f;
    if (c != other.c) return c < other.c;
    return altura < other.altura;
  }
};

// Sturct para representar el nodo de tuberias en el nivel 4
// Un nodo tuberia contiene un estado (struct) una lista de pasos (plan), installs (g), heuristica manhattan (h) y f = h + g
// ademas del impacto ecologico acumulado
struct NodoTuberiaI{
  EstadoTuberiaI  estado;
  ListaCasillasPlan plan;                  
  int g;
  int h;
  int f;
  int impacto_ecologico;
};

// Struct para la cola con prioridades del nivel 4, que organiza segun el numero de installs (g) y heuristica (h)
// En caso de empate se desempata primero por altura y luego por impacto ecologico
struct CompareNodoTuberiaI {
  bool operator()(const NodoTuberiaI &a, const NodoTuberiaI &b) const {
    if (a.g + a.h != b.g + b.h)
        return (a.g + a.h) > (b.g + b.h); 
    if (a.estado.altura != b.estado.altura)
        return a.estado.altura < b.estado.altura;  
    return a.impacto_ecologico > b.impacto_ecologico; 
  }
};

// Enum class nivel 5 para organizar estados
enum class Estructura5 {
  PLANIFICAR,                 // Calcular el plan de tuberías
  MODIFICAR_TERRENO,          // RAISE o DIG en la casilla actual del plan
  INVOCAR_TECNICO,            // Enviar COME al técnico
  MOVER_A_TRAMO,              // Navegar hasta la posición del tramo actual
  ORIENTAR,                   // Girarse para quedar enfrente del técnico
  ESPERAR_TECNICO,            // COME mientras el técnico llega y se coloca
  INSTALL,                    // Ejecutar INSTALL
  FIN         
};

class ComportamientoIngeniero : public Comportamiento {
public:
  // =========================================================================
  // CONSTRUCTORES
  // =========================================================================
  
  /**
   * @brief Constructor para niveles 0, 1 y 6 (sin mapa completo)
   * @param size Tamaño del mapa (si es 0, se inicializa más tarde)
   */
  ComportamientoIngeniero(unsigned int size = 0) : Comportamiento(size) {
    // Inicializar Variables de Estado
    last_action = IDLE;
    tiene_zapatillas = false;
    cambio_giro = false;
    giro45Izq = 0;
    contador_tiempo_giro = 0;
    if(size > 80) max_giros_cons = 50;                                                          // Optimizado con muchas pruebas a 80 y 50
    else max_giros_cons = 550;                                                                  // Optimizado con muchas pruebas a 550
    if(size > 0) mapa_visitadas = vector<vector<int>>(size,vector<int>(size,NO_VISITADA));      // Inicializa a 0 para no visitada
    contador_tiempo = 0;
    if(size > 0) mapa_temporal = vector<vector<int>>(size,vector<int>(size,NO_VISITADA));
  }

  /**
   * @brief Constructor para niveles 2, 3, 4 y 5 (con mapa completo conocido)
   * @param mapaR Mapa de terreno conocido
   * @param mapaC Mapa de cotas conocido
   */
  ComportamientoIngeniero(std::vector<std::vector<unsigned char>> mapaR, std::vector<std::vector<unsigned char>> mapaC): 
    Comportamiento(mapaR, mapaC) {

    hayPlan = false;
    plan.clear();
    hayPlanTuberias = false;
    plan_tuberias.clear();
    tiene_zapatillas = false;
    intentadoBuscar = false;

    nivel5 = Estructura5::PLANIFICAR;         // Empieza planificando
    tramo_actual = 0;
    hayPlan5 = false;    
    ultimo_tramo_f = -1;
    ultimo_tramo_c = -1;
    contador_bloqueo = 0;
  }

  ComportamientoIngeniero(const ComportamientoIngeniero &comport)
      : Comportamiento(comport) {}
  ~ComportamientoIngeniero() {}

  /**
   * @brief Bucle principal de decisión del agente.
   * Estudia los sensores y decide la siguiente acción.
   * 
   * EJEMPLO DE USO:
   * Action accion = think(sensores);
   * return accion; // El motor ejecutará esta acción
   */
  Action think(Sensores sensores);

  ComportamientoIngeniero *clone() {
    return new ComportamientoIngeniero(*this);
  }

  // =========================================================================
  // ÁREA DE IMPLEMENTACIÓN DEL ESTUDIANTE
  // =========================================================================

  // Funciones específicas para cada nivel (para ser implementadas por el alumno)
  
  /**
   * @brief Implementación del Nivel 0.
   * @param sensores Datos actuales de los sensores del agente.
   * @return Acción a realizar.
   */
  Action ComportamientoIngenieroNivel_0(Sensores sensores);
  
  /**
   * @brief Implementación del Nivel 1.
   * @param sensores Datos actuales de los sensores del agente.
   * @return Acción a realizar.
   */
  Action ComportamientoIngenieroNivel_1(Sensores sensores);
  
  /**
   * @brief Implementación del Nivel 2.
   * @param sensores Datos actuales de los sensores del agente.
   * @return Acción a realizar.
   */ 
  Action ComportamientoIngenieroNivel_2(Sensores sensores);
  
  /**
   * @brief Implementación del Nivel 3.
   * @param sensores Datos actuales de los sensores del agente.
   * @return Acción a realizar.
   */
  Action ComportamientoIngenieroNivel_3(Sensores sensores);
  
  /**
   * @brief Implementación del Nivel 4.
   * @param sensores Datos actuales de los sensores del agente.
   * @return Acción a realizar.
   */
  Action ComportamientoIngenieroNivel_4(Sensores sensores);
  
  /**
   * @brief Implementación del Nivel 5.
   * @param sensores Datos actuales de los sensores del agente.
   * @return Acción a realizar.
   */
  Action ComportamientoIngenieroNivel_5(Sensores sensores);
  
  /**
   * @brief Implementación del Nivel 6.
   * @param sensores Datos actuales de los sensores del agente.
   * @return Acción a realizar.
   */
  Action ComportamientoIngenieroNivel_6(Sensores sensores);

protected:
  // =========================================================================
  // FUNCIONES PROPORCIONADAS
  // =========================================================================

  /**
   * @brief Actualiza la información del mapa interno basándose en los sensores.
   * IMPORTANTE: Esta función ya está implementada. Actualiza mapaResultado y mapaCotas
   * con la información de los 16 sensores (casilla actual + 15 casillas alrededor).
   */
  void ActualizarMapa(Sensores sensores);

  /**
   * @brief Comprueba si una casilla es transitable.
   * @param f Fila de la casilla.
   * @param c Columna de la casilla.
   * @param tieneZapatillas Indica si el agente posee zapatillas.
   * @return true si la casilla es transitable (no es muro ni precipicio).
   */
  bool EsCasillaTransitableLevel0(int f, int c, bool tieneZapatillas);

  /**
   * @brief Comprueba si la casilla de delante es accesible por diferencia de altura.
   * REGLAS: Desnivel máximo 1 sin zapatillas, 2 con zapatillas.
   * @param actual Estado actual del agente (fila, columna, orientacion).
   * @return true si el desnivel con la casilla de delante es admisible.
   */
  bool EsAccesiblePorAltura(const ubicacion &actual, bool zap);

  /**
   * @brief Devuelve la posición (fila, columna) de la casilla que hay delante del agente.
   * @param actual Estado actual del agente (fila, columna, orientacion).
   * @return Estado con la fila y columna de la casilla de enfrente.
   */
  ubicacion Delante(const ubicacion &actual) const;

  /**
   * @brief Comprueba si una celda es de tipo transitable por defecto.
   * @param c Carácter que representa el tipo de superficie.
   * @return true si es camino ('C'), zapatillas ('D') o meta ('U').
   */
  bool es_camino(unsigned char c) const;

  /**
 * @brief Imprime por consola la secuencia de acciones de un plan para un agente.
 * @param plan  Lista de acciones del plan.
 */
  void PintaPlan(const list<Action> &plan);

/**
 * @brief Imprime las coordenadas y operaciones de un plan de tubería.
 * @param plan  Lista de pasos (fila, columna, operación).
 */
  void PintaPlan(const list<Paso> &plan);

/**
 * @brief Convierte un plan de acciones en una lista de casillas para
 *        su visualización en el mapa gráfico.
 * @param st    Estado de partida.
 * @param plan  Lista de acciones del plan.
 */
  void VisualizaPlan(const ubicacion &st, const list<Action> &plan);

  /**
 * @brief Convierte un plan de tubería en la lista de casillas usada
 *        por el sistema de visualización.
 * @param st    Estado de partida (no utilizado directamente).
 * @param plan  Lista de pasos del plan de tubería.
 */
  void VisualizaRedTuberias(const list<Paso> &plan);

/**
 * @brief Devuelve el coste de impacto ecologico al realizar el paso p
 * @param p    Paso a realizar
 * @param t    Terreno origen
 * @return     Coste de impacto ecologico
 */
  int CosteEcologico(const Paso &p, char t);

private:

  // =========================================================================
  // FUNCIONES IMPLEMENTADAS POR ALUMNO COMO PARTE DE LA CLASE
  // =========================================================================

  /**
  * @brief Devuelve un entero con el numero de visitas de la casilla i del cono de vision por ese agente
  * @param i casilla del cono que se quiere obtener (i = 1, c = 2, d = 3...)
  * @param sensores
  * @return entero con el numero de veces que se ha visitado esa casilla. 0 para no visitadas
  */
  int NVisitasI(int i, const Sensores &sensores);

  /**
  * @brief Devuelve un entero con el numero de ticks temporales en el que se visito la casilla
  * @param i casilla del cono que se quiere obtener (i = 1, c = 2, d = 3...)
  * @param sensores
  * @return entero con el numero de ticks temporales de la ultima vez que se visito la casilla, 0 para no visitada
  */
  int MarcaTemporalI(int i, const Sensores &sensores);

  /**
  * @brief Determina la mejor opcion entre las 3 casillas que tiene delante. Si encuentra
  *        otro agente en alguna de las opciones, esa la descarta.
  * @param i terreno que hay en la posicion 1 de la superficie (45izq)
  * @param c terreno que hay en la posicion 2 de la superficie (justo delante)
  * @param d terreno que hay en la posicion 3 de la superficie (45dch)
  * @param zap indica si estoy en posesion de las zapatillas
  * @param otro_agente entero con posicion del otro agente entre las 3 casillas delanteras (0 si no hay)
  * @param sensores
  * @return 2 si es mejor WALK, 1 para TURN_SL y 3 para TURN_SR. 0 no hay nada interesante.
  */
  int VeoCasillaInteresanteI(char i, char c, char d, bool zap, int otro_agente, const Sensores &sensores);

  /**
   * @brief Comprueba si una casilla es Explorable en nivel 1 (sendero o camino, acepta tambien D, U, X)
   * @param c tipo de terreno de la casilla a comprobar
   * @return true si la casilla es transitable, false en caso contrario
   */
  bool EsCasillaExplorableI(unsigned char c);

  /**
  * @brief Determina la mejor opcion entre las 3 casillas que tiene delante. Si encuentra
  *        otro agente en alguna de las opciones, esa la descarta.
  *        Adaptado al nivel 1.
  * @param i terreno que hay en la posicion 1 de la superficie (45izq)
  * @param c terreno que hay en la posicion 2 de la superficie (justo delante)
  * @param d terreno que hay en la posicion 3 de la superficie (45dch)
  * @param zap indica si estoy en posesion de las zapatillas
  * @param otro_agente entero con posicion del otro agente entre las 3 casillas delanteras (0 si no hay)
  * @param sensores
  * @return 2 si es mejor WALK, 1 para TURN_SL y 3 para TURN_SR. 0 no hay nada interesante.
  */
  int VeoCasillaExplorableI(char i, char c, char d, bool zap, int otro_agente, const Sensores &sensores);
  
  /**
  * @brief Algoritmo de busqueda en anchura
  * @param inicio Estado inicial de la busqueda
  * @param final Estado final de la busqueda
  * @param terreno Matriz que contiene la informacion del terreno
  * @param altura Matriz que contiene la altura del mapa
  * @return La secuencia de acciones para llegar al estado final
  * @note Devuelve un plan vacio si no es posible encontrar un plan valido
  */
  list<Action> B_Anchura(const EstadoI &inicio, const EstadoI &final, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura);

  /**
  * @brief Obtiene el estado de la siguiente casilla (la que tenga delante)
  * @param st Estado actual
  * @return devuelve estado de la siguiente casilla (la que tenga delante)
  */
  EstadoI NextCasillaIngeniero(const EstadoI &st);

  /**
  * @brief Comprueba si el ingeniero puede hacer walk sobre la siguiente casilla
  * @param st Estado actual 
  * @param terreno matriz con los accientes geograficos
  * @param altura matriz con la altura de las casillas
  * @return true si seria posible hacer WALK para el ingeniero desde esa posicion
  */
  bool CasillaAccesibleIngeniero(const EstadoI &st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura);

  /**
  * @brief Segun la accion a realizar se calcula el resultado de aplicarla al estado actual
  * @param accion Accion que se quiere realizar
  * @param st Estado actual 
  * @param terreno matriz con los accientes geograficos
  * @param altura matriz con la altura de las casillas
  * @return devuelve estado en el que quedaria el agente tras realizar accion
  */
  EstadoI applyI(Action accion, const EstadoI & st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura);

  /**
  * @brief Calcula la lista de pasos para canalizar una tuberia entre dos estados usando el algoritmo A*
  * @param inicio Estado inicial de la busqueda
  * param op_inicio Operacion inicial de la tuberia (si se empieza bajando, dejando o subiendo la tuberia)
  * @param terreno matriz con los accientes geograficos
  * @param altura matriz con la altura de las casillas
  * @param max_ecologico Coste ecologico maximo permitido para el plan de tuberias
  * @param plantas Vector con las plantas U encontradas.
  * @return List<Paso> con la secuencia de pasos para canalizar la tuberia. Devuelve una lista vacia si no es posible canalizar
  */
  ListaCasillasPlan B_Estrella_Tuberias(const EstadoI &inicio, int op_inicio, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura, int max_ecologico, const vector<pair<int,int>> &plantas);

  // =========================================================================
  // VARIABLES DE ESTADO 
  // =========================================================================

  Action last_action;                         // Almacena la ultima acccion ejecutada
  bool tiene_zapatillas;                      // Indica si el agente tiene las zapatillas
  bool cambio_giro;                           // Para saber cuando cambiar el giro predefinido
  int giro45Izq;                              // Indica el numero de giros a la izq que quedan por dar
  int contador_tiempo;                        // Ticks de tiempo
  int contador_tiempo_giro;                   // Contador para cambiar giro predefinido
  int max_giros_cons;                         // Para cambiar giro mas a menudo en mapas pequeños
  vector<vector<int>> mapa_visitadas;         // Matriz para guardar cuantas veces se visita cada casilla
  vector<vector<int>> mapa_temporal;          // Matriz para guardar cuanto hace que se visito una casilla

  static constexpr int NO_VISITADA = 0;       // Evitar numero magico casilla no visitada
  static constexpr char NO_EXPLORADA = '?';   // Evitar char magico casilla no explorada
  
  // Nivel 2 --------------------------------------------------------------------------------------

  bool hayPlan;                               // Indica si hay una plan que ejecutar
  list<Action> plan;                          // Almacena el plan a realizar.

  // Nivel 4 --------------------------------------------------------------------------------------

  bool hayPlanTuberias;                       // Indica si hay un plan de tuberias que ejecutar
  bool intentadoBuscar;                       // Ver si ha intentado Buscar mejor plan una vez
  ListaCasillasPlan  plan_tuberias;           // Almacena el plan de canalizacion de tuberias a realizar

  // Nivel 5 --------------------------------------------------------------------------------------
  Estructura5 nivel5;                       // Enum class para organizar acciones nivel 5
  int tramo_actual;                         // Índice del tramo en ejecución
  list<Paso>::iterator it_tramo;            // Iterador al tramo actual del plan
  list<Action> plan_mov5;                   // Plan de movimiento al tramo
  bool hayPlan5;                            // Si hay plan de movimiento en curso
  int ticks_espera;                         // Ticks esperando al técnico
  int ultimo_tramo_f;
  int ultimo_tramo_c;                       // Casilla ultimo tramo (donde estara tecnico)
  int contador_bloqueo;                     // Nivel 5 
};

#endif
