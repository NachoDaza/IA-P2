#include "ingeniero.hpp"
#include "motorlib/util.h"
#include <iostream>
#include <queue>
#include <set>
#include <limits>
#include <climits>
#include <algorithm>

using namespace std;

// =========================================================================
// ÁREA DE IMPLEMENTACIÓN DEL ESTUDIANTE
// =========================================================================

Action ComportamientoIngeniero::think(Sensores sensores)
{
  Action accion = IDLE;

  // Decisión del agente según el nivel
  switch (sensores.nivel)
  {
  case 0:    accion = ComportamientoIngenieroNivel_0(sensores);    break;
  case 1:    accion = ComportamientoIngenieroNivel_1(sensores);    break;
  case 2:    accion = ComportamientoIngenieroNivel_2(sensores);    break;
  case 3:    accion = ComportamientoIngenieroNivel_3(sensores);    break;
  case 4:    accion = ComportamientoIngenieroNivel_4(sensores);    break;
  case 5:    accion = ComportamientoIngenieroNivel_5(sensores);    break;
  case 6:    accion = ComportamientoIngenieroNivel_6(sensores);    break;
  }

  return accion;
}

// =========================================================================
// FUNCIONES AUXILIARES NIVEL 0 INGENIERO
// =========================================================================

/**
 * @brief Determina si casilla visible por altura
 * @param casilla tipo de terreno
 * @param dif diferencia de altura entre casillas
 * @param zap indica si estoy en posesion de las zapatillas
 * @return 'P' si no es accesible por altura y casilla en otro caso
 */
char VisiblePorAlturaI(char casilla, int dif, bool zap){

  if(abs(dif) <= 1 || (zap && abs(dif) <=2))
    return casilla;
  else 
    return 'P';
}

int ComportamientoIngeniero::NVisitasI(int i, const Sensores &sensores){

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

int ComportamientoIngeniero::MarcaTemporalI(int i, const Sensores &sensores){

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

int ComportamientoIngeniero::VeoCasillaInteresanteI(char i, char c, char d, bool zap, int otro_agente, const Sensores &sensores){

  // Prioridad maxima las plantas de tratamiento vacias
  if(c == 'U' && otro_agente != 2) return 2;
  if(i == 'U' && otro_agente != 1) return 1;
  if(d == 'U' && otro_agente != 3) return 3;

  // Segunda prioridad las zapatillas si no las lleva
  if(!zap){
    if(c == 'D' && otro_agente != 2) return 2;
    if(i == 'D' && otro_agente != 1) return 1;
    if(d == 'D' && otro_agente != 3) return 3;
  }

  // Asigna el numero de veces que ha visitado cada casilla (0 no visitada)
  int visitas_i = NVisitasI(1, sensores);
  int visitas_c = NVisitasI(2, sensores);
  int visitas_d = NVisitasI(3, sensores);

  int prioridad_max = 0;
  float menor_peso =  std::numeric_limits<float>::max();

  // Configurado con muchas pruebas con el bot, no tocar el 0.6f, es el mas optimo, el 1,6 se puede bajar un poco hasta 1.4 
  float peso_i = visitas_i * 1.4f - (contador_tiempo - MarcaTemporalI(1, sensores)) * 0.6f;
  float peso_c = visitas_c * 1.4f - (contador_tiempo - MarcaTemporalI(2, sensores)) * 0.6f;
  float peso_d = visitas_d * 1.4f - (contador_tiempo - MarcaTemporalI(3, sensores)) * 0.6f;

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
int PosAgenteCercaI(char i, char c, char d){

  if(i != '_') return 1;
  else if(c != '_') return 2;
  else if(d != '_') return 3;
  else return 0;
}

bool ComportamientoIngeniero::es_camino(unsigned char c) const{
  return (c == 'C' || c == 'D' || c == 'U');
}

// =========================================================================
// NIVEL 0
// =========================================================================

// Niveles iniciales (Comportamientos reactivos simples)
Action ComportamientoIngeniero::ComportamientoIngenieroNivel_0(Sensores sensores)
{
  Action accion = IDLE;
  // El comportamiento de seguir un camino hasta encontrar una planta de T. Residuos
  // Poner el valor de los sensores de vision sobre los mapas.
  ActualizarMapa(sensores);

  // Incrementa los ticks de tiempo
  contador_tiempo++;
  contador_tiempo_giro++;

  // Actualizacion de variables de estado
  if(sensores.superficie[0] == 'D') tiene_zapatillas = true;

  char i = VisiblePorAlturaI(sensores.superficie[1], sensores.cota[1] - sensores.cota[0], tiene_zapatillas);
  char c = VisiblePorAlturaI(sensores.superficie[2], sensores.cota[2] - sensores.cota[0], tiene_zapatillas);
  char d = VisiblePorAlturaI(sensores.superficie[3], sensores.cota[3] - sensores.cota[0], tiene_zapatillas);

  int otro_agente = PosAgenteCercaI(sensores.agentes[1], sensores.agentes[2], sensores.agentes[3]);

  int pos = VeoCasillaInteresanteI(i, c, d, tiene_zapatillas, otro_agente, sensores);
  
  // Definicion del comportamiento
  // Para el test 20, que quizas molesta al ingeniero si hay otra U mas profunda con diferencia altura
  if(sensores.superficie[0] == 'U') { //Llegue a una U
    
    if((i == 'U' && otro_agente != 1) || (c == 'U' && otro_agente != 2) || (d == 'U' && otro_agente != 3)){

    }else return IDLE;
  }

  switch (pos)
  {
  case 2:    accion = WALK;     break;
  case 1:    accion = TURN_SL;  break;
  case 3:    accion = TURN_SR;  break;
  
  // Por defecto gira der  y cada max_giros_cons ticks de tiempo cambia el giro predefinido
  // Giros mas cambiantes en mapas mas grandes
  default:  if(contador_tiempo_giro > 50){
              contador_tiempo_giro = 0;
              cambio_giro = !cambio_giro;
            }
            if(cambio_giro) accion = TURN_SL; 
            else accion = TURN_SR;  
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
// FUNCIONES AUXILIARES NIVEL 1 INGENIERO
// =========================================================================


bool ComportamientoIngeniero::EsCasillaExplorableI(unsigned char c){

  return (es_camino(c) || c == 'S' || c == 'X');
}

int ComportamientoIngeniero::VeoCasillaExplorableI(char i, char c, char d, bool zap, int otro_agente, const Sensores &sensores){

  // Calculos previos
  // Asigna el numero de veces que ha visitado cada casilla i, c, d (0 no visitada)
  int visitas_i = NVisitasI(1, sensores);
  int visitas_c = NVisitasI(2, sensores);
  int visitas_d = NVisitasI(3, sensores);

  int prioridad_max = 0;
  float menor_peso = std::numeric_limits<float>::max();

  // Misma heuristica n0
  float peso_i = visitas_i * 1.4f - (contador_tiempo - MarcaTemporalI(1, sensores)) * 0.6f;
  float peso_c = visitas_c * 1.4f - (contador_tiempo - MarcaTemporalI(2, sensores)) * 0.6f;
  float peso_d = visitas_d * 1.4f - (contador_tiempo - MarcaTemporalI(3, sensores)) * 0.6f;
  
  //***********************************   PRIORIDADES   *****************************/

  // Prioridad maxima las zapatillas si no las lleva (permite explorar mas)
  if(!zap){
    if(c == 'D' && otro_agente != 2) return 2;
    if(i == 'D' && otro_agente != 1) return 1;
    if(d == 'D' && otro_agente != 3) return 3;
  }
  
  // Primera prioridad: casilla D, U, C, X no visitada
  if(EsCasillaExplorableI(c) && otro_agente != 2 && visitas_c == NO_VISITADA && (es_camino(c) || c == 'X')) return 2;
  if(EsCasillaExplorableI(i) && otro_agente != 1 && visitas_i == NO_VISITADA  && (es_camino(i) || i == 'X')) return 1;
  if(EsCasillaExplorableI(d) && otro_agente != 3 && visitas_d == NO_VISITADA  && (es_camino(d) || d == 'X')) return 3;

  // Segunda prioridad: casilla S no visitada
  if(EsCasillaExplorableI(c) && otro_agente != 2 && visitas_c == NO_VISITADA && c == 'S') return 2;
  if(EsCasillaExplorableI(i) && otro_agente != 1 && visitas_i == NO_VISITADA  && i == 'S') return 1;
  if(EsCasillaExplorableI(d) && otro_agente != 3 && visitas_d == NO_VISITADA  && d == 'S') return 3;

  // Tercera prioridad: C, D, U, X, S que se ha visitado menos veces 
  if(EsCasillaExplorableI(c) && otro_agente != 2 && peso_c < menor_peso){
    menor_peso = peso_c;
    prioridad_max = 2;
  }
  if(EsCasillaExplorableI(i) && otro_agente != 1 && peso_i < menor_peso){
    menor_peso = peso_i;
    prioridad_max = 1;
  }
  if(EsCasillaExplorableI(d) && otro_agente != 3 && peso_d < menor_peso){
    menor_peso = peso_d;
    prioridad_max = 3;
  }

  return prioridad_max;
}
// =========================================================================
// NIVEL 1
// =========================================================================

/**
 * @brief Comportamiento reactivo del ingeniero para el Nivel 1.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoIngeniero::ComportamientoIngenieroNivel_1(Sensores sensores)
{
  Action accion = IDLE;
  // El comportamiento de explorar tantos caminos o senderos como sea posible (nuevos)
  // Poner el valor de los sensores de vision sobre los mapas y mapaResultado
  ActualizarMapa(sensores);

  // Incrementa los ticks de tiempo
  contador_tiempo++;
  contador_tiempo_giro++;

  // Actualizacion de variables de estado
  if(sensores.superficie[0] == 'D') tiene_zapatillas = true;

  char i = VisiblePorAlturaI(sensores.superficie[1], sensores.cota[1] - sensores.cota[0], tiene_zapatillas);
  char c = VisiblePorAlturaI(sensores.superficie[2], sensores.cota[2] - sensores.cota[0], tiene_zapatillas);
  char d = VisiblePorAlturaI(sensores.superficie[3], sensores.cota[3] - sensores.cota[0], tiene_zapatillas);

  int otro_agente = PosAgenteCercaI(sensores.agentes[1], sensores.agentes[2], sensores.agentes[3]);

  int pos = VeoCasillaExplorableI(i, c, d, tiene_zapatillas, otro_agente, sensores);
  
  switch (pos)
  {
  case 2:    accion = WALK;     break;
  case 1:    accion = TURN_SL;  break;
  case 3:    accion = TURN_SR;  break;

  // Por defecto gira der  y cada max_giros_cons ticks de tiempo cambia el giro predefinido
  // Giros mas cambiantes en mapas mas grandes
  default:  if(contador_tiempo_giro > max_giros_cons){
              contador_tiempo_giro = 0;
              cambio_giro = !cambio_giro;
            }
            if(cambio_giro) accion = TURN_SL; 
            else accion = TURN_SR;  
            break;    
  }

  // Si avandona la casilla (avanza) se incrementa el numero de veces que se visito esa casilla y la marca temporal
  if(accion == WALK){
    mapa_visitadas[sensores.posF][sensores.posC]++;
    mapa_temporal[sensores.posF][sensores.posC] = contador_tiempo;
  }

  // Devolver la siguiente accion a hacer
  last_action = accion; 
  return accion;
}

// =========================================================================
// FUNCIONES AUXILIARES NIVEL 2 
// =========================================================================

EstadoI ComportamientoIngeniero::NextCasillaIngeniero(const EstadoI &st){
  EstadoI siguiente = st;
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

bool ComportamientoIngeniero::CasillaAccesibleIngeniero(const EstadoI &st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura){
  EstadoI next = NextCasillaIngeniero(st);
  bool check1 = false, check2 = false;

  // Comprueba limites
  if(next.site.f < 0 || next.site.f >= terreno.size() || next.site.c < 0 || next.site.c >= terreno[0].size())
    return false;

  // Comprueba que no es precipicio ni muro ni bosque (casillas no transitables para ingeniero)
  check1 = terreno[next.site.f][next.site.c] != 'P' && terreno[next.site.f][next.site.c] != 'M'  && terreno[next.site.f][next.site.c] != 'B';

  // Compruebo si la siguiente casilla es accesible por altura
  if(st.zapatillas) check2 = abs(altura[next.site.f][next.site.c] - altura[st.site.f][st.site.c]) <= 2;
  else check2 = abs(altura[next.site.f][next.site.c] - altura[st.site.f][st.site.c]) <= 1;

  return check1 && check2;
}

EstadoI ComportamientoIngeniero::applyI(Action accion, const EstadoI & st, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura){
  EstadoI next = st;
  switch(accion){
    case WALK:
      if (CasillaAccesibleIngeniero(st,terreno,altura)){
        next = NextCasillaIngeniero(st);
      }
      break;
    case TURN_SR: next.site.brujula = (Orientacion) ((next.site.brujula+1)%8);  break;
    case TURN_SL: next.site.brujula = (Orientacion) ((next.site.brujula+7)%8);  break;
    case JUMP:
      EstadoI middle = NextCasillaIngeniero(st);
      EstadoI end = NextCasillaIngeniero(middle);

      if(end.site.f < 0 || end.site.f >= terreno.size() || end.site.c < 0 || end.site.c >= terreno[0].size()) 
        return st;

      // Comprueba casilla intermedia y final son transitables + dif altura entre inicial y final
      if(terreno[middle.site.f][middle.site.c] != 'P' && terreno[middle.site.f][middle.site.c] != 'M'  && terreno[middle.site.f][middle.site.c] != 'B' &&
         terreno[end.site.f][end.site.c] != 'P' && terreno[end.site.f][end.site.c] != 'M'  && terreno[end.site.f][end.site.c] != 'B'){

        int h0 = altura[st.site.f][st.site.c];
        int h2 = altura[end.site.f][end.site.c];
        if((st.zapatillas && abs(h2 - h0) < 3) || (!st.zapatillas && (abs(h2 - h0) < 2)))
          next = end;    
      }
    break;
  }
  return next;
}

/**
 * @brief Devuelve si el estado esta o no en la lista
 * @param st Estado actual   
 * @param lista Lista de estados
 * @return true si el estado esta contenido en la lista o false en caso contrario
 */
bool Find (const NodoI & st, const list<NodoI> &lista){
  auto it = lista.begin();
  while (it != lista.end() and !((*it) == st)){
    it++;
  }
  return (it != lista.end());
}

list<Action> ComportamientoIngeniero::B_Anchura(const EstadoI &inicio, const EstadoI &final, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura){

  NodoI current_node;                 // Nodo actual, inicialmente vale nodo_inicial
  queue<NodoI> frontier;              // Cola con nodos pendientes de explorar, mas eficiente y orden FIFO
  set<EstadoI> explored;              // Set con estados explorados (no tiene en cuenta en sobrecarga la secuencia)
  list<Action> path;                  // Secuencia de acciones encontrada como solucion

  current_node.estado = inicio;
  frontier.push(current_node);

  while(!frontier.empty()){

    // 1. Sacar nodo
    current_node = frontier.front();
    frontier.pop();

    // 2. Si el nodo ya esta se hace skip
    if(explored.count(current_node.estado))
      continue;

    // 3. Actualizar zapatillas
    if(terreno[current_node.estado.site.f][current_node.estado.site.c] == 'D')
      current_node.estado.zapatillas = true; 

    // 4. Marcar como explorado
    explored.insert(current_node.estado); 

    // 5. Comprobar solucion
    if(current_node.estado.site.f == final.site.f && current_node.estado.site.c == final.site.c)
      return current_node.secuencia;

    // ANIADE HIJOS A EXPLORAR
    //----------------------- WALK -------------------------------------------------------//
    NodoI child_Walk = current_node;
    child_Walk.estado = applyI(WALK, current_node.estado, terreno, altura);

    if (!explored.count(child_Walk.estado)){
      child_Walk.secuencia.push_back(WALK);
      frontier.push(child_Walk);
    }
    //----------------------- JUMP -------------------------------------------------------//
    NodoI child_Jump = current_node;
    child_Jump.estado = applyI(JUMP, current_node.estado, terreno, altura);

    if (!explored.count(child_Jump.estado)){
      child_Jump.secuencia.push_back(JUMP);
      frontier.push(child_Jump);
    }
    //----------------------- TURN_SR -------------------------------------------------------//
    NodoI child_TurnSR = current_node;
    child_TurnSR.estado = applyI(TURN_SR, current_node.estado, terreno, altura);

    if (!explored.count(child_TurnSR.estado)){
      child_TurnSR.secuencia.push_back(TURN_SR);
      frontier.push(child_TurnSR);
    }
    //----------------------- TURN_SL -------------------------------------------------------//
    NodoI child_TurnSL = current_node;
    child_TurnSL.estado = applyI(TURN_SL, current_node.estado, terreno, altura);

    if (!explored.count(child_TurnSL.estado)){
      child_TurnSL.secuencia.push_back(TURN_SL);
      frontier.push(child_TurnSL);
    }
  }
  return path;
}

// =========================================================================
// NIVEL 2
// =========================================================================

// Niveles avanzados (Uso de búsqueda)
/**
 * @brief Comportamiento del ingeniero para el Nivel 2 (búsqueda).
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoIngeniero::ComportamientoIngenieroNivel_2(Sensores sensores)
{
  Action accion = IDLE;

  if(!hayPlan){

    EstadoI inicio, fin;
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

    // Si hay conflicto con otro agente no se hace el pop
    if((accion == WALK || accion == JUMP) && (sensores.agentes[2] != '_' || sensores.agentes[6] != '_')){
      accion = IDLE;
    }else{
      plan.pop_front();
    }
  }

  // Si la lista de acciones queda vacia es que no hay plan
  if(plan.size() == 0){
    hayPlan = false;
  }
  return accion;
}

// =========================================================================
// NIVEL 3
// =========================================================================

/**
 * @brief Comportamiento del ingeniero para el Nivel 3.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoIngeniero::ComportamientoIngenieroNivel_3(Sensores sensores)
{
  EstadoI inicio;
  inicio.site.f = sensores.posF;
  inicio.site.c = sensores.posC;
  inicio.site.brujula = sensores.rumbo;
  inicio.zapatillas = tiene_zapatillas;

  bool delante_ocupado = (sensores.agentes[2] != '_' || sensores.agentes[6] != '_');
  bool izquierda_ocupada = (sensores.agentes[1] != '_' || sensores.agentes[4] != '_');
  bool derecha_ocupada = (sensores.agentes[3] != '_' || sensores.agentes[8] != '_');

  // 1. Si alguien delante bloquea el paso, intentar esquivar
  if (delante_ocupado) {
    return TURN_SR;
  }

  // 2. Evitar colision lateral: si hay un agente a la izquierda o derecha, girar en sentido contrario para evitar colision
  if (izquierda_ocupada) {
    return TURN_SR;
  }
  if (derecha_ocupada) {
    return TURN_SL;
  }

  // 3. Movimiento normal
  if (CasillaAccesibleIngeniero(inicio, mapaResultado, mapaCotas)) {
    return WALK;
  }

  // 4. Si no se puede avanzar, intentar girar para buscar una nueva direccion
  return TURN_SR;
}

// =========================================================================
// FUNCIONEES AUXILIARES NIVEL 4
// =========================================================================

ListaCasillasPlan ComportamientoIngeniero::B_Estrella_Tuberias(const EstadoI &inicio, const vector<vector<unsigned char>> &terreno, const vector<vector<unsigned char>> &altura){
  
  priority_queue<NodoTuberiaI, vector<NodoTuberiaI>, CompareNodoTuberiaI> frontier;
  set<EstadoTuberiaI> explored;

  NodoTuberiaI root;
  root.estado.f = inicio.site.f;
  root.estado.c = inicio.site.c;
  root.altura_modificada = vector<vector<int>>(mapaCotas.size(), vector<int>(mapaCotas[0].size()));
  for (int i = 0; i < altura.size(); i++)
        for (int j = 0; j < altura[i].size(); j++)
            root.altura_modificada[i][j] = altura[i][j];
  root.usada = vector<vector<bool>>(altura.size(), vector<bool>(altura[0].size(), false));

  root.g = 0;
  root.h = 0;
  root.f = 0;

  Paso p0;
  p0.fil = inicio.site.f;
  p0.col = inicio.site.c;
  p0.op = 0;

  root.plan.push_back(p0);
  frontier.push(root);

  const int df[4] = {-1, 1, 0, 0};
  const int dc[4] = {0, 0, -1, 1};

  // Buscar las U
  vector<pair<int,int>> objetivos;
  for (int i = 0; i < terreno.size(); i++)
    for (int j = 0; j < terreno[0].size(); j++)
      if (terreno[i][j] == 'U')
        objetivos.push_back({i,j});

  int sf = inicio.site.f;
  int sc = inicio.site.c;

  sort(objetivos.begin(), objetivos.end(),
      [sf, sc](const auto &a, const auto &b) {
          return abs(a.first - sf) + abs(a.second - sc) <
                abs(b.first - sf) + abs(b.second - sc);
      });

  while (!frontier.empty()) {

    // 1. Sacar mejor nodo de abiertos
    NodoTuberiaI current = frontier.top();
    frontier.pop();

    // 2. Comprobar objetivo
    if (terreno[current.estado.f][current.estado.c] == 'U') {
      return current.plan;
    }
    
    // 3. Si ya esta se skipea
    if (explored.count(current.estado))
      continue;

    // 4. Comprobar que no es casilla bosque, muro, precipicio (no transitables para tuberias)
    if (terreno[current.estado.f][current.estado.c] == 'B' || terreno[current.estado.f][current.estado.c] == 'M' 
      || terreno[current.estado.f][current.estado.c] == 'P')
      continue;

    // 5. Marcar como explorado
    explored.insert(current.estado);

    // 6. Expandir nodos hijos (4 movimientos posibles)
    for (int i = 0; i < 4; i++) {

      int nf = current.estado.f + df[i];
      int nc = current.estado.c + dc[i];

      // Comprobar limites
      if (nf < 0 || nc < 0 || nf >= (int)terreno.size() || nc >= (int)terreno[0].size())
        continue;

      // Evitar bosque, precipicios y muros (no transitables para tuberias)
      if (terreno[nf][nc] == 'B' || terreno[nf][nc] == 'M' || terreno[nf][nc] == 'P')
        continue;

      // Restriccion altura, si es insalvable se sale
      int hA = current.altura_modificada[current.estado.f][current.estado.c];
      int hB = current.altura_modificada[nf][nc];
      int diff = hA - hB;

      if (diff > 3 || diff < -1) continue; 

      NodoTuberiaI child = current;
      bool generado = false;

      // ----------------------------------------------------
      // CASO 1: install (0)
      // ----------------------------------------------------
      if (diff == 0) {

          NodoTuberiaI child = current;

          child.estado.f = nf;
          child.estado.c = nc;

          Paso p;
          p.fil = nf;
          p.col = nc;
          p.op = 0;

          child.g = current.g + 10;
          child.plan.push_back(p);

          int h_min = INT_MAX;
          for (auto &u : objetivos)
              h_min = min(h_min, abs(nf - u.first) + abs(nc - u.second));

          child.h = h_min;
          child.f = child.g + child.h;

          frontier.push(child);
      }

      // ----------------------------------------------------
      // CASO 2: diff == 1
      // ----------------------------------------------------
      else if (diff == 1) {

          // 1) intentar subir B
          if (!current.usada[nf][nc]) {

              NodoTuberiaI child = current;

              child.altura_modificada = current.altura_modificada;
              child.usada = current.usada;

              child.altura_modificada[nf][nc]--;

              int hA2 = child.altura_modificada[current.estado.f][current.estado.c];
              int hB2 = child.altura_modificada[nf][nc];

              if (abs(hB2 - hA2) <= 1) {

                  child.usada[nf][nc] = true;

                  Paso p;
                  p.fil = nf;
                  p.col = nc;
                  p.op = 1;

                  child.g = current.g + 1;
                  child.plan.push_back(p);

                  int h_min = INT_MAX;
                  for (auto &u : objetivos)
                      h_min = min(h_min, abs(nf - u.first) + abs(nc - u.second));

                  child.h = h_min;
                  child.f = child.g + child.h;

                  frontier.push(child);
              }
          }

          // 2) install (SIEMPRE como acción independiente)
          NodoTuberiaI child2 = current;

          child2.estado.f = nf;
          child2.estado.c = nc;

          Paso p2;
          p2.fil = nf;
          p2.col = nc;
          p2.op = 0;

          child2.g = current.g + 10;
          child2.plan.push_back(p2);

          int h_min = INT_MAX;
          for (auto &u : objetivos)
              h_min = min(h_min, abs(nf - u.first) + abs(nc - u.second));

          child2.h = h_min;
          child2.f = child2.g + child2.h;

          frontier.push(child2);
      }

      // ----------------------------------------------------
      // CASO 3: diff == -1
      // ----------------------------------------------------
      else if (diff == -1) {

          // 1) subir A
          if (!current.usada[current.estado.f][current.estado.c]) {

              NodoTuberiaI child = current;

              child.altura_modificada = current.altura_modificada;
              child.usada = current.usada;

              child.altura_modificada[current.estado.f][current.estado.c]++;

              int hA2 = child.altura_modificada[current.estado.f][current.estado.c];
              int hB2 = child.altura_modificada[nf][nc];

              if (abs(hB2 - hA2) <= 1) {

                  child.usada[current.estado.f][current.estado.c] = true;

                  Paso p;
                  p.fil = nf;
                  p.col = nc;
                  p.op = 1;

                  child.g = current.g + 1;
                  child.plan.push_back(p);

                  int h_min = INT_MAX;
                  for (auto &u : objetivos)
                      h_min = min(h_min, abs(nf - u.first) + abs(nc - u.second));

                  child.h = h_min;
                  child.f = child.g + child.h;

                  frontier.push(child);
              }
          }

          // 2) bajar B
          if (!current.usada[nf][nc]) {

              NodoTuberiaI child = current;

              child.altura_modificada = current.altura_modificada;
              child.usada = current.usada;

              child.altura_modificada[nf][nc]--;

              int hA2 = child.altura_modificada[current.estado.f][current.estado.c];
              int hB2 = child.altura_modificada[nf][nc];

              if (abs(hB2 - hA2) <= 1) {

                  child.usada[nf][nc] = true;

                  Paso p;
                  p.fil = nf;
                  p.col = nc;
                  p.op = -1;

                  child.g = current.g + 1;
                  child.plan.push_back(p);

                  int h_min = INT_MAX;
                  for (auto &u : objetivos)
                      h_min = min(h_min, abs(nf - u.first) + abs(nc - u.second));

                  child.h = h_min;
                  child.f = child.g + child.h;

                  frontier.push(child);
              }
          }
      }

      // ----------------------------------------------------
      // CASO 4: diff > 1
      // ----------------------------------------------------
      else if (diff > 1) {

          // 1) bajar A
          if (!current.usada[current.estado.f][current.estado.c]) {

              NodoTuberiaI child = current;

              child.altura_modificada = current.altura_modificada;
              child.usada = current.usada;

              child.altura_modificada[current.estado.f][current.estado.c]++;

              int hA2 = child.altura_modificada[current.estado.f][current.estado.c];
              int hB2 = child.altura_modificada[nf][nc];

              if (abs(hB2 - hA2) <= 1) {

                  child.usada[current.estado.f][current.estado.c] = true;

                  Paso p;
                  p.fil = nf;
                  p.col = nc;
                  p.op = 1;

                  child.g = current.g + 1;
                  child.plan.push_back(p);

                  int h_min = INT_MAX;
                  for (auto &u : objetivos)
                      h_min = min(h_min, abs(nf - u.first) + abs(nc - u.second));

                  child.h = h_min;
                  child.f = child.g + child.h;

                  frontier.push(child);
              }
          }

          // 2) bajar B
          if (!current.usada[nf][nc]) {

              NodoTuberiaI child = current;

              child.altura_modificada = current.altura_modificada;
              child.usada = current.usada;

              child.altura_modificada[nf][nc]--;

              int hA2 = child.altura_modificada[current.estado.f][current.estado.c];
              int hB2 = child.altura_modificada[nf][nc];

              if (abs(hB2 - hA2) <= 1) {

                  child.usada[nf][nc] = true;

                  Paso p;
                  p.fil = nf;
                  p.col = nc;
                  p.op = -1;

                  child.g = current.g + 1;
                  child.plan.push_back(p);

                  int h_min = INT_MAX;
                  for (auto &u : objetivos)
                      h_min = min(h_min, abs(nf - u.first) + abs(nc - u.second));

                  child.h = h_min;
                  child.f = child.g + child.h;

                  frontier.push(child);
              }
          }
      }
    }
  }
  return ListaCasillasPlan();
}  

// =========================================================================
// NIVEL 4
// =========================================================================

/**
 * @brief Comportamiento del ingeniero para el Nivel 4.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoIngeniero::ComportamientoIngenieroNivel_4(Sensores sensores)
{
  Action accion = IDLE;

  if (!hayPlanTuberias) {

    EstadoI inicio, fin;

    inicio.site.f = sensores.BelPosF;
    inicio.site.c = sensores.BelPosC;
    inicio.site.brujula = sensores.rumbo;
    inicio.zapatillas = tiene_zapatillas;

    // Planificacion minimzando tuberias e install
    // list<Paso> y un paso tiene fil, col y op (+1 subir, 0 nada, -1 bajar)
    plan_tuberias = B_Estrella_Tuberias(inicio, mapaResultado, mapaCotas);

    // Visualizacion del plan y tuberias, NO PUEDO PASAR INICIO como st...
    VisualizaRedTuberias(plan_tuberias);

    hayPlanTuberias = !plan_tuberias.empty();
  }

  // Ejecutar plan (consumirlo)
  if (hayPlanTuberias && !plan_tuberias.empty()) {

    Paso p = plan_tuberias.front();
    plan_tuberias.pop_front();
    if(p.op == 1) accion = RAISE;
    else if(p.op == -1) accion = DIG;
    else accion = INSTALL;
  }

  if (plan_tuberias.empty()) {
    hayPlanTuberias = false;
  }

  return accion;
}

// =========================================================================
// FUNCIONES AUXILIARES NIVEL 5
// =========================================================================

// =========================================================================
// NIVEL 5
// =========================================================================

/**
 * @brief Comportamiento del ingeniero para el Nivel 5.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoIngeniero::ComportamientoIngenieroNivel_5(Sensores sensores)
{
  return IDLE;
}

/**
 * @brief Comportamiento del ingeniero para el Nivel 6.
 * @param sensores Datos actuales de los sensores.
 * @return Acción a realizar.
 */
Action ComportamientoIngeniero::ComportamientoIngenieroNivel_6(Sensores sensores)
{
  return IDLE;
}

// =========================================================================
// FUNCIONES PROPORCIONADAS
// =========================================================================

/**
 * @brief Actualiza el mapaResultado y mapaCotas con la información de los sensores.
 * @param sensores Datos actuales de los sensores.
 */
void ComportamientoIngeniero::ActualizarMapa(Sensores sensores)
{
  mapaResultado[sensores.posF][sensores.posC] = sensores.superficie[0];
  mapaCotas[sensores.posF][sensores.posC] = sensores.cota[0];

  int pos = 1;
  switch (sensores.rumbo)
  {
  case norte:
    for (int j = 1; j < 4; j++)
      for (int i = -j; i <= j; i++)
      {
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
      for (int i = -j; i <= j; i++)
      {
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
      for (int i = -j; i <= j; i++)
      {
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
      for (int i = -j; i <= j; i++)
      {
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

bool ComportamientoIngeniero::EsCasillaTransitableLevel0(int f, int c, bool tieneZapatillas)
{
  if (f < 0 || f >= mapaResultado.size() || c < 0 || c >= mapaResultado[0].size())
    return false;
  return es_camino(mapaResultado[f][c]); // Solo 'C', 'D', 'U' son transitables en Nivel 0
}

/**
 * @brief Comprueba si la casilla de delante es accesible por diferencia de altura.
 * Para el ingeniero: desnivel máximo 1 sin zapatillas, 2 con zapatillas.
 * @param actual Estado actual del agente (fila, columna, orientacion, zap).
 * @return true si el desnivel con la casilla de delante es admisible.
 */
bool ComportamientoIngeniero::EsAccesiblePorAltura(const ubicacion &actual, bool zap)
{
  ubicacion del = Delante(actual);
  if (del.f < 0 || del.f >= mapaCotas.size() || del.c < 0 || del.c >= mapaCotas[0].size())
    return false;
  int desnivel = abs(mapaCotas[del.f][del.c] - mapaCotas[actual.f][actual.c]);
  if (zap && desnivel > 2)
    return false;
  if (!zap && desnivel > 1)
    return false;
  return true;
}

/**
 * @brief Devuelve la posición (fila, columna) de la casilla que hay delante del agente.
 * Calcula la casilla frontal según la orientación actual (8 direcciones).
 * @param actual Estado actual del agente (fila, columna, orientacion).
 * @return Estado con la fila y columna de la casilla de enfrente.
 */
ubicacion ComportamientoIngeniero::Delante(const ubicacion &actual) const
{
  ubicacion delante = actual;
  switch (actual.brujula)
  {
  case 0:
    delante.f--;
    break; // norte
  case 1:
    delante.f--;
    delante.c++;
    break; // noreste
  case 2:
    delante.c++;
    break; // este
  case 3:
    delante.f++;
    delante.c++;
    break; // sureste
  case 4:
    delante.f++;
    break; // sur
  case 5:
    delante.f++;
    delante.c--;
    break; // suroeste
  case 6:
    delante.c--;
    break; // oeste
  case 7:
    delante.f--;
    delante.c--;
    break; // noroeste
  }
  return delante;
}

/**
 * @brief Imprime por consola la secuencia de acciones de un plan.
 *
 * @param plan  Lista de acciones del plan.
 */
void ComportamientoIngeniero::PintaPlan(const list<Action> &plan)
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
 * @brief Imprime las coordenadas y operaciones de un plan de tubería.
 *
 * @param plan  Lista de pasos (fila, columna, operación),
 *              donde operacion = -1 (DIG), operación = 1 (RAISE).
 */
void ComportamientoIngeniero::PintaPlan(const list<Paso> &plan)
{
  auto it = plan.begin();
  while (it != plan.end())
  {
    cout << it->fil << ", " << it->col << " (" << it->op << ")\n";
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
void ComportamientoIngeniero::VisualizaPlan(const ubicacion &st,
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

/**
 * @brief Convierte un plan de tubería en la lista de casillas usada
 *        por el sistema de visualización.
 *
 * @param st    Estado de partida (no utilizado directamente).
 * @param plan  Lista de pasos del plan de tubería.
 */
void ComportamientoIngeniero::VisualizaRedTuberias(const list<Paso> &plan)
{
  listaCanalizacionTuberias.clear();
  auto it = plan.begin();
  while (it != plan.end())
  {
    listaCanalizacionTuberias.push_back({it->fil, it->col, it->op});
    it++;
  }
}
