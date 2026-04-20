#include "tecnico.hpp"
#include "motorlib/util.h"
#include <iostream>
#include <queue>
#include <set>
#include <limits>
#include <map>

using namespace std;

// =========================================================================
// ÁREA DE IMPLEMENTACIÓN DEL ESTUDIANTE
// =========================================================================

Action ComportamientoTecnico::think(Sensores sensores) {
  Action accion = IDLE;


  // Decisión del agente según el nivel
  switch (sensores.nivel) {
    case 0: accion = ComportamientoTecnicoNivel_0(sensores); break;
    case 1: accion = ComportamientoTecnicoNivel_1(sensores); break;
    case 2: accion = ComportamientoTecnicoNivel_2(sensores); break;
    //case 3: accion = ComportamientoTecnicoNivel_3(sensores); break;
    case 3: accion = ComportamientoTecnicoNivel_E(sensores); break;
    case 4: accion = ComportamientoTecnicoNivel_4(sensores); break;
    case 5: accion = ComportamientoTecnicoNivel_5(sensores); break;
    case 6: accion = ComportamientoTecnicoNivel_6(sensores); break;
  }

  return accion;
}

// =========================================================================
// FUNCIONES AUXILIARES NIVEL 0 TECNICO
// =========================================================================

/**
 * @brief Determina si casilla visible por altura. No tiene en cuenta zapatillas.
 * @param casilla tipo de terreno
 * @param dif diferencia de altura entre casillas
 * @return 'P' si no es accesible por altura y casilla en otro caso
 */
char VisiblePorAlturaT(char casilla, int dif){   

  if(abs(dif) <= 1)
    return casilla;
  else 
    return 'P';
}

int ComportamientoTecnico::NVisitasT(int i, const Sensores &sensores){

  int f0 = sensores.posF;
  int c0 = sensores.posC;

  if(i == 1){
    int fi = f0, ci = c0; 
    switch (sensores.rumbo) {
      case norte:      fi = f0 - 1; ci = c0 - 1;    break;
      case noreste:    fi = f0 - 1; ci = c0;        break;
      case este:       fi = f0 - 1; ci = c0 + 1;    break;
      case sureste:    fi = f0; ci = c0 + 1;        break;
      case sur:        fi = f0 + 1; ci = c0 + 1;    break;
      case suroeste:   fi = f0 + 1; ci = c0;        break;
      case oeste:      fi = f0 + 1; ci = c0 - 1;    break;
      case noroeste:   fi = f0; ci = c0 - 1;        break;
    }
   return this->mapa_visitadas[fi][ci];
  }
  else if(i == 2){
    int fc = f0, cc = c0; 
    switch (sensores.rumbo) {
      case norte:      fc = f0 - 1; cc = c0;        break;
      case noreste:    fc = f0 - 1; cc = c0 + 1;    break;
      case este:       fc = f0; cc = c0 + 1;        break;
      case sureste:    fc = f0 + 1; cc = c0 + 1;    break;
      case sur:        fc = f0 + 1; cc = c0;        break;
      case suroeste:   fc = f0 + 1; cc = c0 - 1;    break;
      case oeste:      fc = f0; cc = c0 - 1;        break;
      case noroeste:   fc = f0 - 1; cc = c0 - 1;    break;
    }
    return this->mapa_visitadas[fc][cc];
  }
  else if(i == 3){
    int fd = f0, cd = c0; 
    switch (sensores.rumbo){
      case norte:      fd = f0 - 1; cd = c0 + 1;    break;
      case noreste:    fd = f0; cd = c0 + 1;        break;
      case este:       fd = f0 + 1; cd = c0 + 1;    break;
      case sureste:    fd = f0 + 1; cd = c0;        break;
      case sur:        fd = f0 + 1; cd = c0 - 1;    break;
      case suroeste:   fd = f0; cd = c0 - 1;        break;
      case oeste:      fd = f0 - 1; cd = c0 - 1;    break;
      case noroeste:   fd = f0 - 1; cd = c0;        break;
    }
    return this->mapa_visitadas[fd][cd];
  }
  else return NO_VISITADA;
}

int ComportamientoTecnico::MarcaTemporalT(int i, const Sensores &sensores){

  int f0 = sensores.posF;
  int c0 = sensores.posC;

  if(i == 1){
    int fi = f0, ci = c0; 
    switch (sensores.rumbo) {
      case norte:      fi = f0 - 1; ci = c0 - 1;    break;
      case noreste:    fi = f0 - 1; ci = c0;        break;
      case este:       fi = f0 - 1; ci = c0 + 1;    break;
      case sureste:    fi = f0; ci = c0 + 1;        break;
      case sur:        fi = f0 + 1; ci = c0 + 1;    break;
      case suroeste:   fi = f0 + 1; ci = c0;        break;
      case oeste:      fi = f0 + 1; ci = c0 - 1;    break;
      case noroeste:   fi = f0; ci = c0 - 1;        break;
    }
    return this->mapa_temporal[fi][ci];
  }
  else if(i == 2){
    int fc = f0, cc = c0; 
    switch (sensores.rumbo) {
      case norte:      fc = f0 - 1; cc = c0;        break;
      case noreste:    fc = f0 - 1; cc = c0 + 1;    break;
      case este:       fc = f0; cc = c0 + 1;        break;
      case sureste:    fc = f0 + 1; cc = c0 + 1;    break;
      case sur:        fc = f0 + 1; cc = c0;        break;
      case suroeste:   fc = f0 + 1; cc = c0 - 1;    break;
      case oeste:      fc = f0; cc = c0 - 1;        break;
      case noroeste:   fc = f0 - 1; cc = c0 - 1;    break;
    }
    return this->mapa_temporal[fc][cc];
  }
  else if(i == 3){
    int fd = f0, cd = c0; 
    switch (sensores.rumbo){
      case norte:      fd = f0 - 1; cd = c0 + 1;    break;
      case noreste:    fd = f0; cd = c0 + 1;        break;
      case este:       fd = f0 + 1; cd = c0 + 1;    break;
      case sureste:    fd = f0 + 1; cd = c0;        break;
      case sur:        fd = f0 + 1; cd = c0 - 1;    break;
      case suroeste:   fd = f0; cd = c0 - 1;        break;
      case oeste:      fd = f0 - 1; cd = c0 - 1;    break;
      case noroeste:   fd = f0 - 1; cd = c0;        break;
    }
    return this->mapa_temporal[fd][cd];
  }
  else return NO_VISITADA;
}

int ComportamientoTecnico::VeoCasillaInteresanteT(char i, char c, char d, int otro_agente, const Sensores &sensores){

  // Prioridad maxima las plantas de tratamiento vacias
  if(c == 'U' && otro_agente != 2) return 2;
  if(i == 'U' && otro_agente != 1) return 1;
  if(d == 'U' && otro_agente != 3) return 3;

  // Asigna el numero de veces que ha visitado cada casilla (0 no visitada)
  int visitas_i = NVisitasT(1, sensores);
  int visitas_c = NVisitasT(2, sensores);
  int visitas_d = NVisitasT(3, sensores);

  int prioridad_max = 0;
  float menor_peso =  std::numeric_limits<float>::max();

  // Configurado con muchas pruebas con el bot, no tocar el 0.6f, es el mas optimo y 1.4
  float peso_i = visitas_i * 1.4f - (contador_tiempo - MarcaTemporalT(1, sensores)) * 0.6f;
  float peso_c = visitas_c * 1.4f - (contador_tiempo - MarcaTemporalT(2, sensores)) * 0.6f;
  float peso_d = visitas_d * 1.4f - (contador_tiempo - MarcaTemporalT(3, sensores)) * 0.6f;

  // Tercera prioridad C D U sin visitar 
  if(es_camino(c) && otro_agente != 2 && visitas_c == NO_VISITADA) return 2;
  if(es_camino(i) && otro_agente != 1 && visitas_i == NO_VISITADA) return 1;
  if(es_camino(d) && otro_agente != 3 && visitas_d == NO_VISITADA) return 3;

  // Cuarta prioridad C D U ya visitadas
  if(es_camino(c) && otro_agente != 2 && peso_c < menor_peso){
    menor_peso = peso_c;
    prioridad_max = 2;
  }
  if(es_camino(i) && otro_agente != 1 && peso_i < menor_peso){
    menor_peso = peso_i;
    prioridad_max = 1;
  }
  if(es_camino(d) && otro_agente != 3 && peso_d < menor_peso){
    menor_peso = peso_d;
    prioridad_max = 3;
  }

  return prioridad_max;
}

/**
  * @brief Determina si hay un agente entre las 3 casillas que tiene inmediatas delante.
  * @param i agente que hay en la posicion delantera izquierda (t para tecnico, i para ingeniero o _ para vacia)
  * @param c agente que hay en la posicion delantera central (t para tecnico, i para ingeniero o _ para vacia)
  * @param d agente que hay en la posicion delantera derecha (t para tecnico, i para ingeniero o _ para vacia)
  * @return 0 si no se detecta otro agente, 1 si se detecta en la casilla diagonal frente/izquierda, 2 enfrente o 3 diagonal frente/derecha
 */
int PosAgenteCercaT(char i, char c, char d){

  if(i != '_') return 1;
  else if(c != '_') return 2;
  else if(d != '_') return 3;
  else return 0;
}

bool ComportamientoTecnico::es_camino(unsigned char c) const {
  return (c == 'C' || c == 'D' || c == 'U');
}

// =========================================================================
// NIVEL 0
// =========================================================================

// Niveles del técnico
Action ComportamientoTecnico::ComportamientoTecnicoNivel_0(Sensores sensores) {

  Action accion = IDLE;
  // El comportamiento de seguir un camino hasta encontrar una planta de T. Residuos
  // Poner el valor de los sensores de vision sobre los mapas.
  ActualizarMapa(sensores);

  // Incrementa los ticks de tiempo
  contador_tiempo++;
  contador_tiempo_giro++;

  // Actualizacion de variables de estado
  if(sensores.superficie[0] == 'D') tiene_zapatillas = true;

  char i = VisiblePorAlturaT(sensores.superficie[1], sensores.cota[1] - sensores.cota[0]);
  char c = VisiblePorAlturaT(sensores.superficie[2], sensores.cota[2] - sensores.cota[0]);
  char d = VisiblePorAlturaT(sensores.superficie[3], sensores.cota[3] - sensores.cota[0]);

  int otro_agente = PosAgenteCercaT(sensores.agentes[1], sensores.agentes[2], sensores.agentes[3]);

  int pos = VeoCasillaInteresanteT(i, c, d, otro_agente, sensores);

  // Definicion del comportamiento
  // Para el test 20, que quizas molesta al ingeniero si hay otra U mas profunda con diferencia altura
  if(sensores.superficie[0] == 'U') { //Llegue a una U
    
    if((i == 'U' && otro_agente != 1) || (c == 'U' && otro_agente != 2) || (d == 'U' && otro_agente != 3)){

    }else return IDLE;
  }
  
  switch (pos)
  {
  case 2:    accion = WALK;    break;
  case 1:    accion = TURN_SL; break;
  case 3:    accion = TURN_SR; break;

  // Por defecto gira izq y cada max_giros_cons ticks de tiempo cambia el giro predefinido
  // Giros mas cambiantes en mapas mas grandes
  default:  if(contador_tiempo_giro > 50){
              contador_tiempo_giro = 0;
              cambio_giro = !cambio_giro;
            }
            if(cambio_giro) accion = TURN_SR; 
            else accion = TURN_SL;  
            break;      
  }

  // Si avandona la casilla (avanza) se incrementa el numero de veces que se visito esa casilla y actualizo marca temporal
  if(accion == WALK){
    mapa_visitadas[sensores.posF][sensores.posC]++;
    mapa_temporal[sensores.posF][sensores.posC] = contador_tiempo;
  }

  // Devolver la siguiente accion a hacer
  last_action = accion; 
  return accion;
}

// =========================================================================
// FUNCIONES AUXILIARES NIVEL 1 TECNICO
// =========================================================================

bool ComportamientoTecnico::EsCasillaExplorableT(unsigned char c){

  return (es_camino(c) || c == 'S' || c == 'X');
}

int ComportamientoTecnico::VeoCasillaExplorableT(char i, char c, char d, int otro_agente, const Sensores &sensores){

  // Asigna el numero de veces que se ha visitado cada casilla i, c, d (0 no visitada)
  int visitas_i = NVisitasT(1, sensores);
  int visitas_c = NVisitasT(2, sensores);
  int visitas_d = NVisitasT(3, sensores);

  int prioridad_max = 0;
  float menor_peso =  std::numeric_limits<float>::max();

  // Misma heuristica n0
  float peso_i = visitas_i * 1.4f - (contador_tiempo - MarcaTemporalT(1, sensores)) * 0.6f;
  float peso_c = visitas_c * 1.4f - (contador_tiempo - MarcaTemporalT(2, sensores)) * 0.6f;
  float peso_d = visitas_d * 1.4f - (contador_tiempo - MarcaTemporalT(3, sensores)) * 0.6f;

  //***********************************   PRIORIDADES   *****************************/

  // Primera prioridad: casilla D, U, C, X no visitada
  if(EsCasillaExplorableT(c) && otro_agente != 2 && visitas_c == NO_VISITADA && (es_camino(c) || c == 'X')) return 2;
  if(EsCasillaExplorableT(i) && otro_agente != 1 && visitas_i == NO_VISITADA  && (es_camino(i) || i == 'X')) return 1;
  if(EsCasillaExplorableT(d) && otro_agente != 3 && visitas_d == NO_VISITADA  && (es_camino(d) || d == 'X')) return 3;

  // Segunda prioridad: casilla S no visitada
  if(EsCasillaExplorableT(c) && otro_agente != 2 && visitas_c == NO_VISITADA && c == 'S') return 2;
  if(EsCasillaExplorableT(i) && otro_agente != 1 && visitas_i == NO_VISITADA  && i == 'S') return 1;
  if(EsCasillaExplorableT(d) && otro_agente != 3 && visitas_d == NO_VISITADA  && d == 'S') return 3;

  // Tercera prioridad: C, D, U, X, S que se ha visitado menos veces 
  if(EsCasillaExplorableT(c) && otro_agente != 2 && peso_c < menor_peso){
    menor_peso = peso_c;
    prioridad_max = 2;
  }
  if(EsCasillaExplorableT(i) && otro_agente != 1 && peso_i < menor_peso){
    menor_peso = peso_i;
    prioridad_max = 1;
  }
  if(EsCasillaExplorableT(d) && otro_agente != 3 && peso_d < menor_peso){
    menor_peso = peso_d;
    prioridad_max = 3;
  }

  return prioridad_max;
}

// =========================================================================
// NIVEL 1
// =========================================================================

/**
 * @brief Comportamiento reactivo del técnico para el Nivel 1.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoTecnico::ComportamientoTecnicoNivel_1(Sensores sensores) {

   Action accion = IDLE;
  // El comportamiento de explorar tantos caminos o senderos como sea posible (nuevos)
  // Poner el valor de los sensores de vision sobre los mapas y mapaResultado
  ActualizarMapa(sensores);

  // Incrementa los ticks de tiempo
  contador_tiempo++;
  contador_tiempo_giro++;

  // Actualizacion de variables de estado
  if(sensores.superficie[0] == 'D') tiene_zapatillas = true;

  char i = VisiblePorAlturaT(sensores.superficie[1], sensores.cota[1] - sensores.cota[0]);
  char c = VisiblePorAlturaT(sensores.superficie[2], sensores.cota[2] - sensores.cota[0]);
  char d = VisiblePorAlturaT(sensores.superficie[3], sensores.cota[3] - sensores.cota[0]);

  int otro_agente = PosAgenteCercaT(sensores.agentes[1], sensores.agentes[2], sensores.agentes[3]);

  int pos = VeoCasillaExplorableT(i, c, d, otro_agente, sensores);
  
  switch (pos)
  {
  case 2:    accion = WALK;     break;
  case 1:    accion = TURN_SL;  break;
  case 3:    accion = TURN_SR;  break;
  
  // Por defecto gira izq y cada max_giros_cons ticks de tiempo cambia el giro predefinido
  // Giros mas cambiantes en mapas mas grandes
  default:  if(contador_tiempo_giro > max_giros_cons){
              contador_tiempo_giro = 0;
              cambio_giro = !cambio_giro;
            }
            if(cambio_giro) accion = TURN_SR; 
            else accion = TURN_SL;  
            break;   
  }

  // Si avandona la casilla (avanza) se incrementa el numero de veces que se visito esa casilla
  if(accion == WALK){
    mapa_visitadas[sensores.posF][sensores.posC]++;
    mapa_temporal[sensores.posF][sensores.posC] = contador_tiempo;
  }

  // Devolver la siguiente accion a hacer
  last_action = accion; 
  return accion;
}

// =========================================================================
// FUNCIONES AUXILIARES NIVEL E
// =========================================================================

EstadoT ComportamientoTecnico::NextCasillaTecnico(const EstadoT &st){
  EstadoT siguiente = st;
  switch (st.site.brujula)
  {
    case norte:     siguiente.site.f = st.site.f - 1;  break;
    case noreste:   siguiente.site.f = st.site.f - 1;  siguiente.site.c = st.site.c + 1;  break;
    case este:      siguiente.site.c = st.site.c + 1;  break;
    case sureste:   siguiente.site.f = st.site.f + 1;  siguiente.site.c = st.site.c + 1;  break;
    case sur:       siguiente.site.f = st.site.f + 1;  break;
    case suroeste:  siguiente.site.f = st.site.f + 1;  siguiente.site.c = st.site.c - 1;  break;
    case oeste:     siguiente.site.c = st.site.c - 1;  break;
    case noroeste:  siguiente.site.f = st.site.f - 1;  siguiente.site.c = st.site.c - 1;
  }
  return siguiente;
}

bool ComportamientoTecnico::CasillaAccesibleTecnico(const EstadoT &st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura){
  EstadoT next = NextCasillaTecnico(st);
  bool check1 = false, check2 = false, check3 = false;

  // Comprueba que no es precipicio ni muro
  check1 = terreno[next.site.f][next.site.c] != 'P' && terreno[next.site.f][next.site.c] != 'M';

  // Comprueba que no es bosque o si es bosque llevo zapatillas
  check2 = terreno[next.site.f][next.site.c] != 'B' || (terreno[next.site.f][next.site.c] == 'B' and st.zapatillas);

  // Comprueba diferencia alturas 
  check3 = abs(altura[next.site.f][next.site.c] - altura[st.site.f][st.site.c]) <= 1;

  return check1 && check2 && check3;
}

EstadoT ComportamientoTecnico::applyT(Action accion, const EstadoT & st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura){
  EstadoT next = st;
  switch(accion){
    case WALK:
      if (CasillaAccesibleTecnico(st,terreno,altura)){
        next = NextCasillaTecnico(st);
      }
      break;
    case TURN_SR: next.site.brujula = (Orientacion) ((next.site.brujula+1)%8);  break;
    case TURN_SL: next.site.brujula = (Orientacion) ((next.site.brujula+7)%8);  break;
  }
  return next;
}

/**
 * @brief Devuelve si el estado esta o no en la lista
 * @param st Estado actual   
 * @param lista Lista de estados
 * @return true si el estado esta contenido en la lista o false en caso contrario
 */
bool Find (const NodoT & st, const list<NodoT> &lista){
  auto it = lista.begin();
  while (it != lista.end() and !((*it) == st)){
    it++;
  }
  return (it != lista.end());
}

list<Action> ComportamientoTecnico::B_Anchura(const EstadoT &inicio, const EstadoT &final, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura){

  NodoT current_node;                 // Nodo actual, inicialmente vale nodo_inicial
  list<NodoT> frontier;               // Lista con nodos pendientes de explorar       CAMBIAR EN N2 Y N3
  set<NodoT> explored;                // Set con nodos explorados
  list<Action> path;                  // Secuencia de acciones encontrada como solucion

  current_node.estado = inicio;
  frontier.push_back(current_node);

  bool SolutionFound = (current_node.estado.site.f == final.site.f && current_node.estado.site.c == final.site.c);

  while(!SolutionFound && !frontier.empty()){

    // Saco de por explorar y meto en exploradas
    frontier.pop_front();
    explored.insert(current_node);

    // Compruebo si estoy en una casilla que da las zapatillas
    if(terreno[current_node.estado.site.f][current_node.estado.site.c] == 'D'){
      current_node.estado.zapatillas = true;
    }

    // Genero el hijo resultante de aplicar la accion walk
    NodoT child_Walk = current_node;
    child_Walk.estado = applyT(WALK, current_node.estado, terreno, altura);

    // Compruebo si el hijo es la solucion
    if(child_Walk.estado.site.f == final.site.f && child_Walk.estado.site.c == final.site.c){
      child_Walk.secuencia.push_back(WALK);
      current_node = child_Walk;
      SolutionFound = true;
    }

    // Si no esta explorado se aniade a por explorar y a secuencia
    else if (explored.find(child_Walk) == explored.end()){
      child_Walk.secuencia.push_back(WALK);
      frontier.push_back(child_Walk);
    }

    // El hijo resultante de aplicar la accion TURN_SR
    if(!SolutionFound){
      NodoT child_TurnSR = current_node;
      child_TurnSR.estado = applyT(TURN_SR, current_node.estado, terreno, altura);
      if(explored.find(child_TurnSR) == explored.end()){
        child_TurnSR.secuencia.push_back(TURN_SR);
        frontier.push_back(child_TurnSR);
      }
    }

    // El hijo resultante de aplicar la accion TURN_SL
    if(!SolutionFound){
      NodoT child_TurnSL = current_node;
      child_TurnSL.estado = applyT(TURN_SL, current_node.estado, terreno, altura);
      if(explored.find(child_TurnSL) == explored.end()){
        child_TurnSL.secuencia.push_back(TURN_SL);
        frontier.push_back(child_TurnSL);
      }
    }

    // Paso a evaluar el siguiente nodo en la lista "frontier"
    if(!SolutionFound && !frontier.empty()){
      current_node = frontier.front();
      while(explored.find(current_node) != explored.end() && !frontier.empty()){
        frontier.pop_front();
        current_node = frontier.front();
      }
    }
  }

  // Devuelvo el camino encontrado
    if(SolutionFound){
      path = current_node.secuencia;
    }
    return path;
}

// =========================================================================
// NIVEL E
// =========================================================================

Action ComportamientoTecnico::ComportamientoTecnicoNivel_E(Sensores sensores){

  Action accion = IDLE;

  if(!hayPlan){
    // Invocar al metodo de busqueda aqui
    EstadoT inicio, fin;
    inicio.site.f = sensores.posF;
    inicio.site.c = sensores.posC;
    inicio.site.brujula = sensores.rumbo;
    inicio.zapatillas = tiene_zapatillas;
    fin.site.f = sensores.BelPosF;
    fin.site.c = sensores.BelPosC;
    plan = B_Anchura(inicio, fin, mapaResultado, mapaCotas);
    VisualizaPlan(inicio.site,plan);
    hayPlan = plan.size() != 0 ;
  }

  // Si hay plan se saca la siguiente accion (front) y se elimina (pop)
  if(hayPlan && plan.size() > 0){
    accion = plan.front();
    plan.pop_front();
  }

  // Si la lista de acciones queda vacia es que no hay plan
  if(plan.size() == 0){
    hayPlan = false;
  }
  return accion;
}

// =========================================================================
// FUNCIONES AUXILIARES NIVEL 3 TECNICO
// =========================================================================

float ComportamientoTecnico::CosteAccionT(unsigned char c, Action a, unsigned char i, unsigned char j){
  int coste_accion = 0;
  switch (a)
  {
    case WALK: 
      switch(c)
      {
        case 'A': coste_accion = 60.0f; break;
        case 'H': coste_accion = 6.0f;  break;
        case 'S': coste_accion = 3.0f;  break;
        default:  coste_accion = 1.0f;  break;
      }
    break;
    case TURN_SL: 
      switch(c)
      {
        case 'A': coste_accion = 5.0f;  break;
        case 'H': coste_accion = 2.0f;  break;
        case 'S': coste_accion = 1.0f;  break;
        default:  coste_accion = 1.0f;  break;
      }
    break;
    case TURN_SR: 
      switch(c)
        {
          case 'A': coste_accion = 5.0f;  break;
          case 'H': coste_accion = 2.0f;  break;
          case 'S': coste_accion = 1.0f;  break;
          default:  coste_accion = 1.0f;  break;
        }
    break;
  
    default:
    break;
  }
  // Esto para el coste extra por desnivel, aplicable a casillas A H S
  if(a == WALK && i > j && coste_accion != 1.0f) coste_accion = coste_accion -2;
  if(a == WALK && i < j && coste_accion != 1.0f) coste_accion = coste_accion + 5;
  return coste_accion;
}

list<Action> ComportamientoTecnico::B_Estrella(const EstadoT &inicio, const EstadoT &final, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura){

  NodoT current_node;                 // Nodo actual, inicialmente vale nodo_inicial
  priority_queue<NodoT, vector<NodoT>, CompareNodoT> frontier;     // Cola con prioridad para ordenar segun costes energia
  map<EstadoT, float> menor_coste;    // Map para guardar menor coste para llegar al estadoT
  list<Action> path;                  // Secuencia de acciones encontrada como solucion

  // Inicializar nodo
  current_node.estado = inicio;
  current_node.coste1 = 0;
  current_node.coste2 =  max(abs(inicio.site.f - final.site.f),abs(inicio.site.c - final.site.c));
  current_node.coste = current_node.coste1 + current_node.coste2;
  frontier.push(current_node);
  menor_coste[inicio] = 0;

  while(!frontier.empty()){

    // 1. Sacar mejor nodo (menor coste)
    current_node = frontier.top();
    frontier.pop();

    // 2. Actualizar zapatillas
    if(terreno[current_node.estado.site.f][current_node.estado.site.c] == 'D')
      current_node.estado.zapatillas = true; 

    EstadoT st = current_node.estado;
    float coste_actual = current_node.coste1; 

    // 3. Si el nodo ya esta se hace skip
    if(menor_coste.count(st) && coste_actual > menor_coste[st])
      continue;

    // Marca mejor coste visto
    menor_coste[st] = coste_actual;
    
    // 4. Comprobar solucion
    if(st.site.f == final.site.f && st.site.c == final.site.c)
      return current_node.secuencia;

    // ANIADE HIJOS A EXPLORAR
    //----------------------- WALK -------------------------------------------------------//
    NodoT child_Walk = current_node;
    child_Walk.estado = applyT(WALK, current_node.estado, terreno, altura);

    // Actualizar valores coste
    child_Walk.coste1 = current_node.coste1 + CosteAccionT(terreno[current_node.estado.site.f][current_node.estado.site.c], WALK, 
      altura[current_node.estado.site.f][current_node.estado.site.c], altura[child_Walk.estado.site.f][child_Walk.estado.site.c]);
    child_Walk.coste2 = max(abs(child_Walk.estado.site.f - final.site.f), abs(child_Walk.estado.site.c - final.site.c));

    child_Walk.coste = child_Walk.coste1 + child_Walk.coste2;

    // Introducir hijo en resultado y "por explorar"
    child_Walk.secuencia.push_back(WALK);

    if(!menor_coste.count(child_Walk.estado) || child_Walk.coste1 < menor_coste[child_Walk.estado]){
      menor_coste[child_Walk.estado] = child_Walk.coste1;
      frontier.push(child_Walk);
    }
    
    //----------------------- TURN_SR -------------------------------------------------------//
    NodoT child_TurnSR = current_node;
    child_TurnSR.estado = applyT(TURN_SR, current_node.estado, terreno, altura);

    // Actualizar valores coste
    child_TurnSR.coste1 = current_node.coste1 + CosteAccionT(terreno[current_node.estado.site.f][current_node.estado.site.c], TURN_SR, 1, 1);
    child_TurnSR.coste2 = max(abs(child_TurnSR.estado.site.f - final.site.f), abs(child_TurnSR.estado.site.c - final.site.c));
    child_TurnSR.coste = child_TurnSR.coste1 + child_TurnSR.coste2;

    // Introducir hijo en resultado y "por explorar"
    child_TurnSR.secuencia.push_back(TURN_SR);
    
    if(!menor_coste.count(child_TurnSR.estado) || child_TurnSR.coste1 < menor_coste[child_TurnSR.estado]){
      menor_coste[child_TurnSR.estado] = child_TurnSR.coste1;
      frontier.push(child_TurnSR);
    }
    
    //----------------------- TURN_SL -------------------------------------------------------//
    NodoT child_TurnSL = current_node;
    child_TurnSL.estado = applyT(TURN_SL, current_node.estado, terreno, altura);

    // Actualizar valores coste
    child_TurnSL.coste1 = current_node.coste1 + CosteAccionT(terreno[current_node.estado.site.f][current_node.estado.site.c], TURN_SL, 1, 1);
    child_TurnSL.coste2 = max(abs(child_TurnSL.estado.site.f - final.site.f), abs(child_TurnSL.estado.site.c - final.site.c));
    child_TurnSL.coste = child_TurnSL.coste1 + child_TurnSL.coste2;

    // Introducir hijo en resultado y "por explorar"
    child_TurnSL.secuencia.push_back(TURN_SL);
    
    if(!menor_coste.count(child_TurnSL.estado) || child_TurnSL.coste1 < menor_coste[child_TurnSL.estado]){
      menor_coste[child_TurnSL.estado] = child_TurnSL.coste1;
      frontier.push(child_TurnSL);
    }
  }

  return path;
}

// =========================================================================
// NIVEL 2 y 3
// =========================================================================

/**
 * @brief Comportamiento del técnico para el Nivel 2.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoTecnico::ComportamientoTecnicoNivel_2(Sensores sensores) {
  return IDLE;
}

/**
 * @brief Comportamiento del técnico para el Nivel 3.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoTecnico::ComportamientoTecnicoNivel_3(Sensores sensores) {
  Action accion = IDLE;

  if(!hayPlan){
    // Invocar al metodo de busqueda aqui
    EstadoT inicio, fin;
    inicio.site.f = sensores.posF;
    inicio.site.c = sensores.posC;
    inicio.site.brujula = sensores.rumbo;
    inicio.zapatillas = tiene_zapatillas;
    fin.site.f = sensores.BelPosF;
    fin.site.c = sensores.BelPosC;
    plan = B_Estrella(inicio, fin, mapaResultado, mapaCotas);
    VisualizaPlan(inicio.site,plan);
    hayPlan = plan.size() != 0 ;
  }

  // Si hay plan se saca la siguiente accion (front) y se elimina (pop)
  if(hayPlan && plan.size() > 0){
    accion = plan.front();
    plan.pop_front();
  }

  // Si la lista de acciones queda vacia es que no hay plan
  if(plan.size() == 0){
    hayPlan = false;
  }
  return accion;
}

// =========================================================================
// FUNCIONES AUXILIARES NIVEL 4 TECNICO
// =========================================================================

/**
 * @brief Comportamiento del técnico para el Nivel 4.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoTecnico::ComportamientoTecnicoNivel_4(Sensores sensores) {
  return IDLE;
}

/**
 * @brief Comportamiento del técnico para el Nivel 5.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoTecnico::ComportamientoTecnicoNivel_5(Sensores sensores) {
  return IDLE;
}

/**
 * @brief Comportamiento del técnico para el Nivel 6.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoTecnico::ComportamientoTecnicoNivel_6(Sensores sensores) {
  return IDLE;
}




// =========================================================================
// FUNCIONES PROPORCIONADAS
// =========================================================================

/**
 * @brief Actualiza el mapaResultado y mapaCotas con la información de los sensores.
 * @param sensores Datos actuales de los sensores.
 */
void ComportamientoTecnico::ActualizarMapa(Sensores sensores) {
  mapaResultado[sensores.posF][sensores.posC] = sensores.superficie[0];
  mapaCotas[sensores.posF][sensores.posC] = sensores.cota[0];

  int pos = 1;
  switch (sensores.rumbo) {
    case norte:
      for (int j = 1; j < 4; j++)
        for (int i = -j; i <= j; i++) {
          mapaResultado[sensores.posF - j][sensores.posC + i] = sensores.superficie[pos];
          mapaCotas[sensores.posF - j][sensores.posC + i] = sensores.cota[pos++];
        }
      break;
    case noreste:
      mapaResultado[sensores.posF - 1][sensores.posC] = sensores.superficie[1];
      mapaCotas[sensores.posF - 1][sensores.posC] = sensores.cota[1];
      mapaResultado[sensores.posF - 1][sensores.posC + 1] = sensores.superficie[2];
      mapaCotas[sensores.posF - 1][sensores.posC + 1] = sensores.cota[2];
      mapaResultado[sensores.posF][sensores.posC + 1] = sensores.superficie[3];
      mapaCotas[sensores.posF][sensores.posC + 1] = sensores.cota[3];
      mapaResultado[sensores.posF - 2][sensores.posC] = sensores.superficie[4];
      mapaCotas[sensores.posF - 2][sensores.posC] = sensores.cota[4];
      mapaResultado[sensores.posF - 2][sensores.posC + 1] = sensores.superficie[5];
      mapaCotas[sensores.posF - 2][sensores.posC + 1] = sensores.cota[5];
      mapaResultado[sensores.posF - 2][sensores.posC + 2] = sensores.superficie[6];
      mapaCotas[sensores.posF - 2][sensores.posC + 2] = sensores.cota[6];
      mapaResultado[sensores.posF - 1][sensores.posC + 2] = sensores.superficie[7];
      mapaCotas[sensores.posF - 1][sensores.posC + 2] = sensores.cota[7];
      mapaResultado[sensores.posF][sensores.posC + 2] = sensores.superficie[8];
      mapaCotas[sensores.posF][sensores.posC + 2] = sensores.cota[8];
      mapaResultado[sensores.posF - 3][sensores.posC] = sensores.superficie[9];
      mapaCotas[sensores.posF - 3][sensores.posC] = sensores.cota[9];
      mapaResultado[sensores.posF - 3][sensores.posC + 1] = sensores.superficie[10];
      mapaCotas[sensores.posF - 3][sensores.posC + 1] = sensores.cota[10];
      mapaResultado[sensores.posF - 3][sensores.posC + 2] = sensores.superficie[11];
      mapaCotas[sensores.posF - 3][sensores.posC + 2] = sensores.cota[11];
      mapaResultado[sensores.posF - 3][sensores.posC + 3] = sensores.superficie[12];
      mapaCotas[sensores.posF - 3][sensores.posC + 3] = sensores.cota[12];
      mapaResultado[sensores.posF - 2][sensores.posC + 3] = sensores.superficie[13];
      mapaCotas[sensores.posF - 2][sensores.posC + 3] = sensores.cota[13];
      mapaResultado[sensores.posF - 1][sensores.posC + 3] = sensores.superficie[14];
      mapaCotas[sensores.posF - 1][sensores.posC + 3] = sensores.cota[14];
      mapaResultado[sensores.posF][sensores.posC + 3] = sensores.superficie[15];
      mapaCotas[sensores.posF][sensores.posC + 3] = sensores.cota[15];
      break;
    case este:
      for (int j = 1; j < 4; j++)
        for (int i = -j; i <= j; i++) {
          mapaResultado[sensores.posF + i][sensores.posC + j] = sensores.superficie[pos];
          mapaCotas[sensores.posF + i][sensores.posC + j] = sensores.cota[pos++];
        }
      break;
    case sureste:
      mapaResultado[sensores.posF][sensores.posC + 1] = sensores.superficie[1];
      mapaCotas[sensores.posF][sensores.posC + 1] = sensores.cota[1];
      mapaResultado[sensores.posF + 1][sensores.posC + 1] = sensores.superficie[2];
      mapaCotas[sensores.posF + 1][sensores.posC + 1] = sensores.cota[2];
      mapaResultado[sensores.posF + 1][sensores.posC] = sensores.superficie[3];
      mapaCotas[sensores.posF + 1][sensores.posC] = sensores.cota[3];
      mapaResultado[sensores.posF][sensores.posC + 2] = sensores.superficie[4];
      mapaCotas[sensores.posF][sensores.posC + 2] = sensores.cota[4];
      mapaResultado[sensores.posF + 1][sensores.posC + 2] = sensores.superficie[5];
      mapaCotas[sensores.posF + 1][sensores.posC + 2] = sensores.cota[5];
      mapaResultado[sensores.posF + 2][sensores.posC + 2] = sensores.superficie[6];
      mapaCotas[sensores.posF + 2][sensores.posC + 2] = sensores.cota[6];
      mapaResultado[sensores.posF + 2][sensores.posC + 1] = sensores.superficie[7];
      mapaCotas[sensores.posF + 2][sensores.posC + 1] = sensores.cota[7];
      mapaResultado[sensores.posF + 2][sensores.posC] = sensores.superficie[8];
      mapaCotas[sensores.posF + 2][sensores.posC] = sensores.cota[8];
      mapaResultado[sensores.posF][sensores.posC + 3] = sensores.superficie[9];
      mapaCotas[sensores.posF][sensores.posC + 3] = sensores.cota[9];
      mapaResultado[sensores.posF + 1][sensores.posC + 3] = sensores.superficie[10];
      mapaCotas[sensores.posF + 1][sensores.posC + 3] = sensores.cota[10];
      mapaResultado[sensores.posF + 2][sensores.posC + 3] = sensores.superficie[11];
      mapaCotas[sensores.posF + 2][sensores.posC + 3] = sensores.cota[11];
      mapaResultado[sensores.posF + 3][sensores.posC + 3] = sensores.superficie[12];
      mapaCotas[sensores.posF + 3][sensores.posC + 3] = sensores.cota[12];
      mapaResultado[sensores.posF + 3][sensores.posC + 2] = sensores.superficie[13];
      mapaCotas[sensores.posF + 3][sensores.posC + 2] = sensores.cota[13];
      mapaResultado[sensores.posF + 3][sensores.posC + 1] = sensores.superficie[14];
      mapaCotas[sensores.posF + 3][sensores.posC + 1] = sensores.cota[14];
      mapaResultado[sensores.posF + 3][sensores.posC] = sensores.superficie[15];
      mapaCotas[sensores.posF + 3][sensores.posC] = sensores.cota[15];
      break;
    case sur:
      for (int j = 1; j < 4; j++)
        for (int i = -j; i <= j; i++) {
          mapaResultado[sensores.posF + j][sensores.posC - i] = sensores.superficie[pos];
          mapaCotas[sensores.posF + j][sensores.posC - i] = sensores.cota[pos++];
        }
      break;
    case suroeste:
      mapaResultado[sensores.posF + 1][sensores.posC] = sensores.superficie[1];
      mapaCotas[sensores.posF + 1][sensores.posC] = sensores.cota[1];
      mapaResultado[sensores.posF + 1][sensores.posC - 1] = sensores.superficie[2];
      mapaCotas[sensores.posF + 1][sensores.posC - 1] = sensores.cota[2];
      mapaResultado[sensores.posF][sensores.posC - 1] = sensores.superficie[3];
      mapaCotas[sensores.posF][sensores.posC - 1] = sensores.cota[3];
      mapaResultado[sensores.posF + 2][sensores.posC] = sensores.superficie[4];
      mapaCotas[sensores.posF + 2][sensores.posC] = sensores.cota[4];
      mapaResultado[sensores.posF + 2][sensores.posC - 1] = sensores.superficie[5];
      mapaCotas[sensores.posF + 2][sensores.posC - 1] = sensores.cota[5];
      mapaResultado[sensores.posF + 2][sensores.posC - 2] = sensores.superficie[6];
      mapaCotas[sensores.posF + 2][sensores.posC - 2] = sensores.cota[6];
      mapaResultado[sensores.posF + 1][sensores.posC - 2] = sensores.superficie[7];
      mapaCotas[sensores.posF + 1][sensores.posC - 2] = sensores.cota[7];
      mapaResultado[sensores.posF][sensores.posC - 2] = sensores.superficie[8];
      mapaCotas[sensores.posF][sensores.posC - 2] = sensores.cota[8];
      mapaResultado[sensores.posF + 3][sensores.posC] = sensores.superficie[9];
      mapaCotas[sensores.posF + 3][sensores.posC] = sensores.cota[9];
      mapaResultado[sensores.posF + 3][sensores.posC - 1] = sensores.superficie[10];
      mapaCotas[sensores.posF + 3][sensores.posC - 1] = sensores.cota[10];
      mapaResultado[sensores.posF + 3][sensores.posC - 2] = sensores.superficie[11];
      mapaCotas[sensores.posF + 3][sensores.posC - 2] = sensores.cota[11];
      mapaResultado[sensores.posF + 3][sensores.posC - 3] = sensores.superficie[12];
      mapaCotas[sensores.posF + 3][sensores.posC - 3] = sensores.cota[12];
      mapaResultado[sensores.posF + 2][sensores.posC - 3] = sensores.superficie[13];
      mapaCotas[sensores.posF + 2][sensores.posC - 3] = sensores.cota[13];
      mapaResultado[sensores.posF + 1][sensores.posC - 3] = sensores.superficie[14];
      mapaCotas[sensores.posF + 1][sensores.posC - 3] = sensores.cota[14];
      mapaResultado[sensores.posF][sensores.posC - 3] = sensores.superficie[15];
      mapaCotas[sensores.posF][sensores.posC - 3] = sensores.cota[15];
      break;
    case oeste:
      for (int j = 1; j < 4; j++)
        for (int i = -j; i <= j; i++) {
          mapaResultado[sensores.posF - i][sensores.posC - j] = sensores.superficie[pos];
          mapaCotas[sensores.posF - i][sensores.posC - j] = sensores.cota[pos++];
        }
      break;
    case noroeste:
      mapaResultado[sensores.posF][sensores.posC - 1] = sensores.superficie[1];
      mapaCotas[sensores.posF][sensores.posC - 1] = sensores.cota[1];
      mapaResultado[sensores.posF - 1][sensores.posC - 1] = sensores.superficie[2];
      mapaCotas[sensores.posF - 1][sensores.posC - 1] = sensores.cota[2];
      mapaResultado[sensores.posF - 1][sensores.posC] = sensores.superficie[3];
      mapaCotas[sensores.posF - 1][sensores.posC] = sensores.cota[3];
      mapaResultado[sensores.posF][sensores.posC - 2] = sensores.superficie[4];
      mapaCotas[sensores.posF][sensores.posC - 2] = sensores.cota[4];
      mapaResultado[sensores.posF - 1][sensores.posC - 2] = sensores.superficie[5];
      mapaCotas[sensores.posF - 1][sensores.posC - 2] = sensores.cota[5];
      mapaResultado[sensores.posF - 2][sensores.posC - 2] = sensores.superficie[6];
      mapaCotas[sensores.posF - 2][sensores.posC - 2] = sensores.cota[6];
      mapaResultado[sensores.posF - 2][sensores.posC - 1] = sensores.superficie[7];
      mapaCotas[sensores.posF - 2][sensores.posC - 1] = sensores.cota[7];
      mapaResultado[sensores.posF - 2][sensores.posC] = sensores.superficie[8];
      mapaCotas[sensores.posF - 2][sensores.posC] = sensores.cota[8];
      mapaResultado[sensores.posF][sensores.posC - 3] = sensores.superficie[9];
      mapaCotas[sensores.posF][sensores.posC - 3] = sensores.cota[9];
      mapaResultado[sensores.posF - 1][sensores.posC - 3] = sensores.superficie[10];
      mapaCotas[sensores.posF - 1][sensores.posC - 3] = sensores.cota[10];
      mapaResultado[sensores.posF - 2][sensores.posC - 3] = sensores.superficie[11];
      mapaCotas[sensores.posF - 2][sensores.posC - 3] = sensores.cota[11];
      mapaResultado[sensores.posF - 3][sensores.posC - 3] = sensores.superficie[12];
      mapaCotas[sensores.posF - 3][sensores.posC - 3] = sensores.cota[12];
      mapaResultado[sensores.posF - 3][sensores.posC - 2] = sensores.superficie[13];
      mapaCotas[sensores.posF - 3][sensores.posC - 2] = sensores.cota[13];
      mapaResultado[sensores.posF - 3][sensores.posC - 1] = sensores.superficie[14];
      mapaCotas[sensores.posF - 3][sensores.posC - 1] = sensores.cota[14];
      mapaResultado[sensores.posF - 3][sensores.posC] = sensores.superficie[15];
      mapaCotas[sensores.posF - 3][sensores.posC] = sensores.cota[15];
      break;
  }
}

bool ComportamientoTecnico::EsCasillaTransitableLevel0(int f, int c, bool tieneZapatillas) {
  if (f < 0 || f >= mapaResultado.size() || c < 0 || c >= mapaResultado[0].size()) return false;
  return es_camino(mapaResultado[f][c]);  // Solo 'C', 'D', 'U' son transitables en Nivel 0
}

/**
 * @brief Comprueba si la casilla de delante es accesible por diferencia de altura.
 * Para el técnico: desnivel máximo siempre 1.
 * @param actual Estado actual del agente (fila, columna, orientacion).
 * @return true si el desnivel con la casilla de delante es admisible.
 */
bool ComportamientoTecnico::EsAccesiblePorAltura(const ubicacion &actual) {
  ubicacion del = Delante(actual);
  if (del.f < 0 || del.f >= mapaCotas.size() || del.c < 0 || del.c >= mapaCotas[0].size()) return false;
  int desnivel = abs(mapaCotas[del.f][del.c] - mapaCotas[actual.f][actual.c]);
  if (desnivel > 1) return false;
  return true;
}

/**
 * @brief Devuelve la posición (fila, columna) de la casilla que hay delante del agente.
 * Calcula la casilla frontal según la orientación actual (8 direcciones).
 * @param actual Estado actual del agente (fila, columna, orientacion).
 * @return Estado con la fila y columna de la casilla de enfrente.
 */
ubicacion ComportamientoTecnico::Delante(const ubicacion &actual) const {
  ubicacion delante = actual;
  switch (actual.brujula) {
    case 0: delante.f--; break;                        // norte
    case 1: delante.f--; delante.c++; break;     // noreste
    case 2: delante.c++; break;                     // este
    case 3: delante.f++; delante.c++; break;     // sureste
    case 4: delante.f++; break;                        // sur
    case 5: delante.f++; delante.c--; break;     // suroeste
    case 6: delante.c--; break;                     // oeste
    case 7: delante.f--; delante.c--; break;     // noroeste
  }
  return delante;
}


/**
 * @brief Imprime por consola la secuencia de acciones de un plan.
 *
 * @param plan  Lista de acciones del plan.
 */
void ComportamientoTecnico::PintaPlan(const list<Action> &plan)
{
  auto it = plan.begin();
  while (it != plan.end())
  {
    if (*it == WALK)
    {
      cout << "W ";
    }
    else if (*it == JUMP)
    {
      cout << "J ";
    }
    else if (*it == TURN_SR)
    {
      cout << "r ";
    }
    else if (*it == TURN_SL)
    {
      cout << "l ";
    }
    else if (*it == COME)
    {
      cout << "C ";
    }
    else if (*it == IDLE)
    {
      cout << "I ";
    }
    else
    {
      cout << "-_ ";
    }
    it++;
  }
  cout << "( longitud " << plan.size() << ")" << endl;
}



/**
 * @brief Convierte un plan de acciones en una lista de casillas para
 *        su visualización en el mapa 2D.
 *
 * @param st    Estado de partida.
 * @param plan  Lista de acciones del plan.
 */
void ComportamientoTecnico::VisualizaPlan(const ubicacion &st,
                                            const list<Action> &plan)
{
   listaPlanCasillas.clear();
  ubicacion cst = st;

  listaPlanCasillas.push_back({cst.f, cst.c, WALK});
  auto it = plan.begin();
  while (it != plan.end())
  {

    switch (*it)
    {
    case JUMP:
      switch (cst.brujula)
      {
      case 0:
        cst.f--;
        break;
      case 1:
        cst.f--;
        cst.c++;
        break;
      case 2:
        cst.c++;
        break;
      case 3:
        cst.f++;
        cst.c++;
        break;
      case 4:
        cst.f++;
        break;
      case 5:
        cst.f++;
        cst.c--;
        break;
      case 6:
        cst.c--;
        break;
      case 7:
        cst.f--;
        cst.c--;
        break;
      }
      if (cst.f >= 0 && cst.f < mapaResultado.size() &&
          cst.c >= 0 && cst.c < mapaResultado[0].size())
        listaPlanCasillas.push_back({cst.f, cst.c, JUMP});
    case WALK:
      switch (cst.brujula)
      {
      case 0:
        cst.f--;
        break;
      case 1:
        cst.f--;
        cst.c++;
        break;
      case 2:
        cst.c++;
        break;
      case 3:
        cst.f++;
        cst.c++;
        break;
      case 4:
        cst.f++;
        break;
      case 5:
        cst.f++;
        cst.c--;
        break;
      case 6:
        cst.c--;
        break;
      case 7:
        cst.f--;
        cst.c--;
        break;
      }
      if (cst.f >= 0 && cst.f < mapaResultado.size() &&
          cst.c >= 0 && cst.c < mapaResultado[0].size())
        listaPlanCasillas.push_back({cst.f, cst.c, WALK});
      break;
    case TURN_SR:
      cst.brujula = (Orientacion) (( (int) cst.brujula + 1) % 8);
      break;
    case TURN_SL:
      cst.brujula = (Orientacion) (( (int) cst.brujula + 7) % 8);
      break;
    }
    it++;
  }
}


