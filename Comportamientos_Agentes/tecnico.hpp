#ifndef COMPORTAMIENTOTECNICO_H
#define COMPORTAMIENTOTECNICO_H

#include <chrono>
#include <time.h>
#include <thread>
#include <list>
#include <set>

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

 // Struct para representar un estado en nivel 3 del tecnico
  struct EstadoT{
    ubicacion site;
    bool zapatillas;
    bool operator==(const EstadoT &st) const{
      return site == st.site && zapatillas == st.zapatillas;
    }
    bool operator<(const EstadoT &st) const{
      if (site.f < st.site.f) return true;
      if (site.f == st.site.f && site.c < st.site.c) return true;
      if (site.f == st.site.f && site.c == st.site.c && site.brujula < st.site.brujula) return true;
      if (site.f == st.site.f && site.c == st.site.c && site.brujula == st.site.brujula && zapatillas < st.zapatillas) return true;
      return false;
    }
  };

  // Sturct para representar el nodo en el nivel 3 del tecnico
  struct NodoT{
    EstadoT estado;
    list<Action> secuencia;                       // Almacena acciones realizadas desde el estado inicial

    float coste1;                                 // Coste desde el inicio (real)
    float coste2;                                 // Coste hasta el final (ideal)
    float coste;                                  // Coste total

    bool operator==(const NodoT &node) const{
      return estado == node.estado;
    }

    bool operator<(const NodoT &node) const{
      if (estado.site.f < node.estado.site.f) return true;
      else if (estado.site.f == node.estado.site.f and estado.site.c < node.estado.site.c) return true;
      else if (estado.site.f == node.estado.site.f and estado.site.c == node.estado.site.c and estado.site.brujula <
      node.estado.site.brujula) return true;
      else if (estado.site.f == node.estado.site.f and estado.site.c == node.estado.site.c and estado.site.brujula ==
      node.estado.site.brujula and estado.zapatillas < node.estado.zapatillas) return true;
    else return false;
    }
  };

  // Struct para comparar nodos en la cola con prioridad, menor f mayor prioridad
  struct CompareNodoT{
    bool operator()(const NodoT &a, const NodoT &b) const {
      return a.coste > b.coste;  
    }
  };

class ComportamientoTecnico : public Comportamiento {
public:

  // =========================================================================
  // CONSTRUCTORES
  // =========================================================================
  
  /**
   * @brief Constructor para niveles 0, 1 y 6 (sin mapa completo)
   * @param size Tamaño del mapa (si es 0, se inicializa más tarde)
   */
  ComportamientoTecnico(unsigned int size = 0) : Comportamiento(size) {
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
  ComportamientoTecnico(std::vector<std::vector<unsigned char>> mapaR, 
                       std::vector<std::vector<unsigned char>> mapaC): 
                       Comportamiento(mapaR, mapaC) {
    // Inicializar Variables de Estado
    hayPlan = false;
    tiene_zapatillas = false;

  }

  ComportamientoTecnico(const ComportamientoTecnico &comport): Comportamiento(comport) {}
  ~ComportamientoTecnico() {}

  /**
   * @brief Bucle principal de decisión del técnico.
   * Estudia los sensores y decide la siguiente acción.
   * 
   * EJEMPLO DE USO:
   * Action accion = think(sensores);
   * return accion; // El motor ejecutará esta acción
   */
  Action think(Sensores sensores);

  ComportamientoTecnico *clone() {
    return new ComportamientoTecnico(*this);
  }

  // =========================================================================
  // ÁREA DE IMPLEMENTACIÓN DEL ESTUDIANTE
  // =========================================================================

/**
 * @brief Comportamiento del técnico para el Nivel 0.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
  Action ComportamientoTecnicoNivel_0(Sensores sensores);
  
/**
 * @brief Comportamiento del técnico para el Nivel 1.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
  Action ComportamientoTecnicoNivel_1(Sensores sensores);

  /**
 * @brief Comportamiento del técnico para el tutorial 2.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
  Action ComportamientoTecnicoNivel_E(Sensores sensores);
  
/**
 * @brief Comportamiento del técnico para el Nivel 2.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
  Action ComportamientoTecnicoNivel_2(Sensores sensores);
  
/**
 * @brief Comportamiento del técnico para el Nivel 3.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
  Action ComportamientoTecnicoNivel_3(Sensores sensores);
  
/**
 * @brief Comportamiento del técnico para el Nivel 4.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
  Action ComportamientoTecnicoNivel_4(Sensores sensores);
  
/**
 * @brief Comportamiento del técnico para el Nivel 5.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
  Action ComportamientoTecnicoNivel_5(Sensores sensores);
  
/**
 * @brief Comportamiento del técnico para el Nivel 6.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
  Action ComportamientoTecnicoNivel_6(Sensores sensores);

protected:
  // =========================================================================
  // FUNCIONES PROPORCIONADAS
  // =========================================================================

  /**
   * @brief Actualiza el mapaResultado y mapaCotas con la información de los sensores.
   * IMPORTANTE: Esta función ya está implementada. Actualiza mapaResultado y mapaCotas
   * con la información de los 16 sensores.
   */
  void ActualizarMapa(Sensores sensores);

  /**
   * @brief Determina si una casilla es transitable para el técnico.
   * NOTA: El técnico puede tener reglas de transitabilidad diferentes al ingeniero.
   * @param f Fila de la casilla.
   * @param c Columna de la casilla.
   * @param tieneZapatillas Indica si el agente posee las zapatillas.
   * @return true si la casilla es transitable.
   */
  bool EsCasillaTransitableLevel0(int f, int c, bool tieneZapatillas);


  /**
   * @brief Comprueba si la casilla de delante es accesible por diferencia de altura.
   * REGLA PARA TÉCNICO: Desnivel máximo siempre 1 (independiente de zapatillas).
   * @param actual Estado actual del agente (fila, columna, orientacion).
   * @return true si el desnivel con la casilla de delante es admisible.
   */
  bool EsAccesiblePorAltura(const ubicacion &actual);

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
  int NVisitasT(int i, const Sensores &sensores);

  /**
  * @brief Devuelve un entero con el numero de ticks temporales en el que se visito la casilla
  * @param i casilla del cono que se quiere obtener (i = 1, c = 2, d = 3...)
  * @param sensores
  * @return entero con el numero de ticks temporales de la ultima vez que se visito la casilla, 0 para no visitada
  */
  int MarcaTemporalT(int i, const Sensores &sensores);

  /**
  * @brief Determina la mejor opcion entre las 3 casillas que tiene delante. Si encuentra
  *        otro agente en alguna de las opciones, esa la descarta.
  * @param i terreno que hay en la posicion 1 de la superficie (45izq)
  * @param c terreno que hay en la posicion 2 de la superficie (justo delante)
  * @param d terreno que hay en la posicion 3 de la superficie (45dch)
  * @param otro_agente entero con posicion del otro agente entre las 3 casillas delanteras (0 si no hay)
  * @param sensores
  * @return 2 si es mejor WALK, 1 para TURN_SL y 3 para TURN_SR. 0 no hay nada interesante.
  */
  int VeoCasillaInteresanteT(char i, char c, char d, int otro_agente, const Sensores &sensores);

  /**
   * @brief Comprueba si una casilla es Explorable en nivel 1 (sendero o camino, acepta tambien D, U, X)
   * @param c tipo de terreno de la casilla a comprobar
   * @return true si la casilla es transitable, false en caso contrario
   */
  bool EsCasillaExplorableT(unsigned char c);

  /**
  * @brief Determina la mejor opcion entre las 3 casillas que tiene delante. Si encuentra
  *        otro agente en alguna de las opciones, esa la descarta.
  *        Adaptado al nivel 1.
  * @param i terreno que hay en la posicion 1 de la superficie (45izq)
  * @param c terreno que hay en la posicion 2 de la superficie (justo delante)
  * @param d terreno que hay en la posicion 3 de la superficie (45dch)
  * @param otro_agente entero con posicion del otro agente entre las 3 casillas delanteras (0 si no hay)
  * @param sensores
  * @return 2 si es mejor WALK, 1 para TURN_SL y 3 para TURN_SR. 0 no hay nada interesante.
  */
  int VeoCasillaExplorableT(char i, char c, char d, int otro_agente, const Sensores &sensores);

  /**
  * @brief Primera aproximacion a la busqueda en anchura
  * @param inicio Estado inicial de la busqueda
  * @param final Estado final de la busqueda
  * @param terreno Matriz que contiene la informacion del terreno
  * @param altura Matriz que contiene la altura del mapa
  * @return La secuencia de acciones para llegar al estado final
  * @note Devuelve un plan vacio si no es posible encontrar un plan valido
  */
  list<Action> B_Anchura(const EstadoT &inicio, const EstadoT &final, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura);

  /**
  * @brief Obtiene el estado en el que queda el tecnico tras realizar una accion
  * @param st Estado actual
  * @return devuelve estado en el que quedaria el agente tras realizar accion
  */
  EstadoT NextCasillaTecnico(const EstadoT &st);

  /**
  * @brief Comprueba si el tecnico puede hacer walk sobre la siguiente casilla
  * @param st Estado actual 
  * @param terreno matriz con los accientes geograficos
  * @param altura matriz con la altura de las casillas
  * @return true si seria posible hacer WALK para el tecnico desde esa posicion
  */
  bool CasillaAccesibleTecnico(const EstadoT &st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura);

  /**
  * @brief Segun la accion a realizar se calcula el resultado de aplicarla al estado actual
  * @param accion Accion que se quiere realizar
  * @param st Estado actual 
  * @param terreno matriz con los accientes geograficos
  * @param altura matriz con la altura de las casillas
  * @return devuelve estado en el que quedaria el agente tras realizar accion
  */
  EstadoT applyT(Action accion, const EstadoT & st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura);
  
  /**
  * @brief Algoritmo busqueda estrella
  * @param inicio Estado inicial de la busqueda
  * @param final Estado final de la busqueda
  * @param terreno Matriz que contiene la informacion del terreno
  * @param altura Matriz que contiene la altura del mapa
  * @return La secuencia de acciones para llegar al estado final
  * @note Devuelve un plan vacio si no es posible encontrar un plan valido
  */
  list<Action> B_Estrella(const EstadoT &inicio, const EstadoT &final, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura);

  /**
   * @brief Obtiene el coste de hacer una accion en una casilla
   * @param c Terreno actual
   * @param a Accion a realizar
   * @param i altura casilla actual
   * @param j altura casilla destino
   * @return Devuelve un float con el coste energetico al realizar la accion
   */
  float CosteAccionT(unsigned char c, Action a, unsigned char i, unsigned char j);

  // =========================================================================
  // VARIABLES DE ESTADO 
  // =========================================================================

  Action last_action;               // Almacena la ultima acccion ejecutada
  bool tiene_zapatillas;            // Indica si el agente tiene las zapatillas
  bool cambio_giro;                           // Para saber cuando cambiar el giro predefinido
  int giro45Izq;                    // Indica el numero de giros a la izq que quedan por dar
  int contador_tiempo;                        // Ticks de tiempo
  int contador_tiempo_giro;                   // Contador para cambiar giro predefinido
  int max_giros_cons;                         // Para cambiar giro mas a menudo en mapas pequeños
  vector<vector<int>> mapa_visitadas;         // Matriz para guardar cuantas veces se visita cada casilla
  vector<vector<int>> mapa_temporal;          // Matriz para guardar cuanto hace que se visito una casilla

  static constexpr int NO_VISITADA = 0;       // Evitar numero magico casilla no visitada
  static constexpr char NO_EXPLORADA = '?';   // Evitar char magico casilla no explorada

  // Nivel E

  bool hayPlan;                               // Indica si hay una plan que ejecutar
  list<Action> plan;                          // Almacena el plan a realizar.
};

#endif
