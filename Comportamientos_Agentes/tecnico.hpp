#ifndef COMPORTAMIENTOTECNICO_H
#define COMPORTAMIENTOTECNICO_H

#include <chrono>
#include <time.h>
#include <thread>
#include <list>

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
    giro45Izq = 0;
    if(size > 0) mapa_visitadas = vector<vector<int>>(size,vector<int>(size,NO_VISITADA));  // Inicializa a 0 para no visitada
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
   * @brief Comprueba si una casilla es Explorable en nivel 1 (sendero o camino, acepta tambien D, U, X, H, A)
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
  * @brief Aplica el coste segun accion y casilla actual
  * @param f float con el peso actual (interes) de la casilla
  * @param i entero con la posicion de la casilla, 1 para diagonal izquierda, 2 central y 3 diagonal derecha
  * @param x char con el tipo de casilla actual
  */
  void AplicarCosteAccionT(float &f, int i, char x);

  /**
  * @brief Devuelve el coste minimo de pasar por casilla x
  * @param x char con el tipo de casilla 
  * @return entero con el coste minimo de pasar por dicha casilla
  */
  int CosteWalkCasillaT(char x);

  /**
  * @brief Devuelve el coste minimo de girar en la casilla x
  * @param x char con el tipo de casilla 
  * @return entero con el coste minimo de girar en dicha casilla
  */
  int CosteGiroCasillaT(char x);

  // =========================================================================
  // VARIABLES DE ESTADO 
  // =========================================================================

  Action last_action;               // Almacena la ultima acccion ejecutada
  bool tiene_zapatillas;            // Indica si el agente tiene las zapatillas
  int giro45Izq;                    // Indica el numero de giros a la izq que quedan por dar
  vector<vector<int>> mapa_visitadas;         // Matriz para guardar cuantas veces se visita cada casilla
  vector<vector<int>> mapa_temporal;          // Matriz para guardar cuanto hace que se visito una casilla
  int contador_tiempo;                        // Ticks de tiempo

  static constexpr int NO_VISITADA = 0;      // Evitar numero magico casilla no visitada
  static constexpr char NO_EXPLORADA = '?';   // Evitar char magico casilla no explorada

};

#endif
