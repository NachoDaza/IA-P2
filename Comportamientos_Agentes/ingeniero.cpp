#include "ingeniero.hpp"
#include "motorlib/util.h"
#include <iostream>
#include <queue>
#include <set>
#include <limits>
#include <climits>
#include <algorithm>
#include <unordered_map>
#include <string>
#include <iterator>
#include <vector>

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

/**
 * @brief Localiza la ubicacion de las plantas U del terreno y las guarda en un vector.
 * @param terreno Matriz con las casillas del mapa completo.
 * @return vector<pair<int,int>> plantas
 */
vector<pair<int,int>> LocalizarPlantas(const vector<vector<unsigned char>> &terreno) {
    vector<pair<int,int>> plantas;
    for (int i = 0; i < terreno.size(); i++) {
        for (int j = 0; j < terreno[0].size(); j++) {
            if (terreno[i][j] == 'U') {
                plantas.push_back({i,j});
            }
        }
    }
    return plantas;
}

/**
 * @brief Calcula la heuristica Manhattan abs(f - f_obj) + abs(c - c_obj) de un estado a la planta mas cercana de plantas.
 * @param st EstadoTuberiaI del tramo a calcular heuristica.
 * @param plantas Vector de par de int con la fila y columna de cada planta encontrada.
 * @return Devuelve un int con la heuristica a la planta mas cercana.
 */
int getHeuristica(const EstadoTuberiaI &st, const vector<pair<int,int>> &plantas) {
    int h = INT_MAX;
    for (const auto &planta : plantas) {
        int dist = abs(st.f - planta.first) + abs(st.c - planta.second);
        if(dist < h) h = dist;
    }
    return h;
}

/**
 * @brief Funcion que elimina la planta mas cercana si se excede el coste ecologico.
 * @param st Estado que sera el inicial de la belkanita para buscar la U mas cercana.
 * @param plantas Vector con las plantas U encontradas.
 */
void EliminarPlantaMasCercana(const EstadoI &st, vector<pair<int,int>> &plantas){
  int menor_dist = INT_MAX;
  for(const auto &planta : plantas){
    int dist = abs(st.site.f - planta.first) + abs(st.site.c - planta.second);
    if(dist < menor_dist) menor_dist = dist;
  }
  int n = 0;
  for(int i = 0; i < plantas.size(); i++){
    int dist = abs(st.site.f - plantas[i].first) + abs(st.site.c - plantas[i].second);
    if(dist == menor_dist){ n = i; break; }
  }
  plantas.erase(plantas.begin() + n);
}

ListaCasillasPlan ComportamientoIngeniero::B_Estrella_Tuberias(const EstadoI &inicio, int op_inicio, const vector<vector<unsigned char>> &terreno, 
  const vector<vector<unsigned char>> &altura, int max_ecologico, const vector<pair<int,int>> &plantas){
  
  priority_queue<NodoTuberiaI, vector<NodoTuberiaI>, CompareNodoTuberiaI> frontier;
  map<EstadoTuberiaI, pair<int,int>> best_g;

  NodoTuberiaI root;
  root.estado.f = inicio.site.f;
  root.estado.c = inicio.site.c;
  root.estado.altura = altura[inicio.site.f][inicio.site.c];
  root.plan.clear();
  root.g = 0;
  root.impacto_ecologico = 0;

  ListaCasillasPlan best_plan;
  int best_cost = INT_MAX;

  root.h = getHeuristica(root.estado, plantas);
  root.f = root.g + root.h;

  char t_root = terreno[inicio.site.f][inicio.site.c];
  Paso p0;
  p0.fil = inicio.site.f;
  p0.col = inicio.site.c;
  p0.op = op_inicio;

  if(op_inicio != 0) root.impacto_ecologico += CosteEcologico(p0, t_root);
  root.impacto_ecologico += CosteEcologico(p0, t_root);
  root.estado.altura += op_inicio; 

  root.plan.push_back(p0);
  frontier.push(root);

  const int df[4] = {-1, 1, 0, 0};
  const int dc[4] = {0, 0, -1, 1};

  while (!frontier.empty()) {

    // SACAR MEJOR NODO
    NodoTuberiaI current = frontier.top();
    frontier.pop();

    // PODA POR COSTE ECOLOGICO EXCEDIDO
    if(current.impacto_ecologico > max_ecologico){
      continue;
    }

    // SI ESTA Y TIENE PEOR G SE SALTA
    auto it = best_g.find(current.estado);

    if (it != best_g.end() && current.g > it->second.first) 
      continue;

    // SI ESTA Y TIENE MISMO G PERO PEOR IMPACTO SE SALTA
    if (it != best_g.end() && current.g == it->second.first && 
        current.impacto_ecologico > it->second.second)
        continue;
    
    best_g[current.estado] = {current.g, current.impacto_ecologico};

    // SI NO TIENE MEJOR COSTE NO SE INSERTA
    if (current.f > best_cost)
      continue;

    // OBJETIVO
    if (terreno[current.estado.f][current.estado.c] == 'U') {
        if (current.f <= best_cost) {
            best_cost = current.f;
            best_plan = current.plan;
        }
        continue;
    }
    // EXPANDIR 
    for (int i = 0; i < 4; i++) {

      int nf = current.estado.f + df[i];
      int nc = current.estado.c + dc[i];

      // LIMITES
      if (nf < 0 || nc < 0 || nf >= (int)terreno.size() || nc >= (int)terreno[0].size())
        continue;

      // RESTRICCIONES TERRENO
      if (terreno[nf][nc] == 'B' || terreno[nf][nc] == 'M' || terreno[nf][nc] == 'P')
        continue;

      int alt_A = current.estado.altura; // Altura inamovible de donde partimos
      int alt_B_orig = altura[nf][nc];           // Altura natural del destino

      // SOLO SE MODIFICA DESTINO
      int ops[] = {0, 1, -1};
      for (int opB : ops) {
        
        // RESTRICCIONES PARA DIG / RAISE SEGUN GUION
        if (opB == 1 && (alt_B_orig >= 9 || terreno[nf][nc] == 'A')) continue;
        if (opB == -1 && (alt_B_orig <= 1 || terreno[nf][nc] == 'A')) continue;

        int alt_B_nueva = alt_B_orig + opB;

        // POR GRAVEDAD
        if (alt_B_nueva == alt_A || alt_B_nueva == alt_A - 1) {
          
          Paso p; 
          p.fil = nf; 
          p.col = nc; 
          p.op = opB;

          // PARA CALCULAR COSTE INSTALL TENER EN CUENTA AMBAS CASILLAS TECNICO + INGENIERO
          char t_origen = terreno[current.estado.f][current.estado.c];
          char t_destino = terreno[nf][nc];

          Paso p_orig; 
          p_orig.fil = current.estado.f; 
          p_orig.col = current.estado.c; 
          p_orig.op = 0;

          Paso p_dest; 
          p_dest.fil = nf; 
          p_dest.col = nc; 
          p_dest.op = 0;

         int nuevo_eco = current.impacto_ecologico + CosteEcologico(p_orig, t_origen) + CosteEcologico(p_dest, t_destino); 

          if (opB != 0) nuevo_eco += CosteEcologico(p, t_destino);  
          
          if (nuevo_eco > max_ecologico) continue;

          EstadoTuberiaI next_st = {nf, nc, alt_B_nueva};
          int nuevo_g = current.g + 1;

          auto it2 = best_g.find(next_st);
          
          // SI ES NUEVO O MEJOR EN ECOLOGICO CON MISMOS INSTALL
          if (it2 == best_g.end() || nuevo_g < it2->second.first || 
             (nuevo_g == it2->second.first && nuevo_eco < it2->second.second)) {
              
              //best_g[next_st] = {nuevo_g, nuevo_eco};

              NodoTuberiaI child;
              child.estado = next_st;
              child.g = nuevo_g;
              child.impacto_ecologico = nuevo_eco;
              child.h = getHeuristica(child.estado, plantas);
              child.f = child.g + child.h;
              
              child.plan = current.plan;
              child.plan.push_back(p); 

              frontier.push(child);
          }
        }
      }        
    }
  }
  return best_plan;
}  

int ComportamientoIngeniero::CosteEcologico(const Paso &p, char t){
  switch(p.op){
    case 0: switch(t){
      case 'A': return 50;
      case 'H': return 45;
      case 'S': return 25;
      case 'C': case 'U': return 15;
      default : return 30;
    }
    case 1: switch(t){
      case 'H': return 55;
      case 'S': return 30;
      case 'C': case 'U': return 10;
      default : return 40;
    }
    case -1: switch(t){
      case 'H': return 65;
      case 'S': return 40;
      case 'C': case 'U': return 25;
      default : return 50;
    }
    default: return 0;
  }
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

  if (!hayPlanTuberias && !intentadoBuscar) {

    intentadoBuscar = true;

    EstadoI inicio;
    inicio.site.f = sensores.BelPosF;
    inicio.site.c = sensores.BelPosC;
    inicio.site.brujula = sensores.rumbo;
    inicio.zapatillas = tiene_zapatillas;
    char terreno_belkanita = mapaResultado[inicio.site.f][inicio.site.c];
    int alt_belkanita = mapaCotas[inicio.site.f][inicio.site.c];

    ListaCasillasPlan mejor_plan;

    // EXPLORAR LOS 3 POSIBLES ESTADOS DISTINTOS DE LA CASILLA BELKANITA
    for(int op_inicio : {1, 0, -1}){

      if (terreno_belkanita == 'A' && op_inicio != 0) continue;
      if (op_inicio ==  1 && alt_belkanita >= 9)   continue;
      if (op_inicio == -1 && alt_belkanita <= 1)   continue;
    
      vector<pair<int,int>> plantas = LocalizarPlantas(mapaResultado);
      cout << "Plantas: " << plantas.size() << endl;

      ListaCasillasPlan actual;
      while(!plantas.empty()){
        actual = B_Estrella_Tuberias(inicio, op_inicio, mapaResultado, mapaCotas, sensores.max_ecologico, plantas);

        // SI ENCUENTRA PLAN
        if (!actual.empty()) break;       

        // SI NO ELIMINA LA MAS CERCANA
        EliminarPlantaMasCercana(inicio, plantas); 
      }

      if(!actual.empty() && (mejor_plan.empty() || actual.size() < mejor_plan.size())){
        mejor_plan = actual;
      }
    }
    plan_tuberias = mejor_plan;
    VisualizaRedTuberias(plan_tuberias);
    hayPlanTuberias = !plan_tuberias.empty();
  }

  return IDLE;
}

// =========================================================================
// FUNCIONES AUXILIARES NIVEL 5
// =========================================================================
 
/**
 * @brief Devuelve el número de giros necesarios para estar bien orientado
 * @param fi int con la fila del ingeniero
 * @param ci int con la columna del ingeniero
 * @param fobj int con la fila objetivo a la que mirar
 * @param cobj int con la columna objetivo a la que mirar
 * @param rumbo rumbo actual (brujula) del tecnico
 * @return Devuelve IDLE si ya está orientado, sino devuelve cuanto girar (-4 es 4 izq, 4 es 4 der, 0 es nada)
 */
static int GirarHaciaI(int fi, int ci, int fobj, int cobj, Orientacion rumbo) {
  // Solo admite orientaciones cardinales ortogonales (N/S/E/O).
  int df = fobj - fi;
  int dc = cobj - ci;

  Orientacion objetivo;
  if      (df < 0 && dc == 0) objetivo = norte;
  else if (df > 0 && dc == 0) objetivo = sur;
  else if (df == 0 && dc > 0) objetivo = este;
  else if (df == 0 && dc < 0) objetivo = oeste;
  else return 0; // no adyacente ortogonal

  if (rumbo == objetivo) return 0;

  // Calcular giro mas corto
  int diff = ((int)objetivo - (int)rumbo + 8) % 8;
  if (diff <= 4) return diff;
  else           return diff - 8;
}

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
  // 1. PLANIFICAR IGUAL QUE EN NIVEL 4 -----------------------------------------------------------------------
  if (nivel5 == Estructura5::PLANIFICAR) {
    if (!hayPlanTuberias && !intentadoBuscar) {
      intentadoBuscar = true;

      EstadoI inicio;
      inicio.site.f    = sensores.BelPosF;
      inicio.site.c    = sensores.BelPosC;
      inicio.site.brujula = sensores.rumbo;
      inicio.zapatillas   = tiene_zapatillas;

      char t_bel   = mapaResultado[inicio.site.f][inicio.site.c];
      int  alt_bel = mapaCotas[inicio.site.f][inicio.site.c];

      ListaCasillasPlan mejor_plan;
      for (int op_inicio : {1, 0, -1}) {
        if (t_bel == 'A' && op_inicio != 0) continue;
        if (op_inicio ==  1 && alt_bel >= 9) continue;
        if (op_inicio == -1 && alt_bel <= 1) continue;

        vector<pair<int,int>> plantas = LocalizarPlantas(mapaResultado);
        ListaCasillasPlan actual;
        while (!plantas.empty()) {
          actual = B_Estrella_Tuberias(inicio, op_inicio, mapaResultado, mapaCotas,
                                        sensores.max_ecologico, plantas);
          if (!actual.empty()) break;
          EliminarPlantaMasCercana(inicio, plantas);
        }
        if (!actual.empty() && (mejor_plan.empty() || actual.size() < mejor_plan.size()))
          mejor_plan = actual;
      }

      plan_tuberias = mejor_plan;
      VisualizaRedTuberias(plan_tuberias);
      hayPlanTuberias = !plan_tuberias.empty();
    }
    // ESTABLECER INICIO
    if (hayPlanTuberias) {
      it_tramo    = plan_tuberias.begin();
      tramo_actual = 0;
      nivel5        = Estructura5::MODIFICAR_TERRENO;
    }
    return IDLE;
  }

  // TRAS PLANIFICAR BUSCAR FINAL ---------------------------------------------------------------------
  if (it_tramo == plan_tuberias.end() || nivel5 == Estructura5::FIN) {
    return IDLE;
  }

  // FILA, COL Y OP DE TRAMO (PASO) ------------------------------------------------------------------
  int tf = it_tramo->fil;
  int tc = it_tramo->col;
  int op = it_tramo->op;

  // 2. MODIFICAR TERRENO EN CADA CASILLA SI ES NECESARIO DEL PLAN-----------------------------------------
  if (nivel5 == Estructura5::MODIFICAR_TERRENO) {

    // Si el ingeniero no está en la casilla del tramo, primero hay que ir
    if (sensores.posF != tf || sensores.posC != tc) {

      // Navegar al tramo: construir plan si no hay, como nivel 2 BUSQUEDA ANCHURA
      if (!hayPlan5 || plan_mov5.empty()) {
        EstadoI ini5, fin5;
        ini5.site.f = sensores.posF; 
        ini5.site.c = sensores.posC;
        ini5.site.brujula = sensores.rumbo; 
        ini5.zapatillas = tiene_zapatillas;
        fin5.site.f = tf; 
        fin5.site.c = tc;
        fin5.site.brujula = norte; 
        fin5.zapatillas = tiene_zapatillas;
        plan_mov5 = B_Anchura(ini5, fin5, mapaResultado, mapaCotas);
        hayPlan5 = !plan_mov5.empty();
        VisualizaPlan(ini5.site, plan_mov5);
      }
      if (hayPlan5 && !plan_mov5.empty()) {
        Action a = plan_mov5.front();
        if ((a == WALK || a == JUMP) &&
          (sensores.agentes[2] != '_' || sensores.agentes[6] != '_')) {
          contador_bloqueo++;
          if (contador_bloqueo > 10) {
            contador_bloqueo = 0;
            ubicacion del = Delante({sensores.posF, sensores.posC, sensores.rumbo});
            unsigned char terreno_original = mapaResultado[del.f][del.c];
            mapaResultado[del.f][del.c] = 'P';
            EstadoI ini5, fin5;
            ini5.site.f = sensores.posF;
            ini5.site.c = sensores.posC;
            ini5.site.brujula = sensores.rumbo;
            ini5.zapatillas = tiene_zapatillas;
            fin5.site.f = tf;
            fin5.site.c = tc;
            fin5.site.brujula = norte;
            fin5.zapatillas = tiene_zapatillas;
            plan_mov5 = B_Anchura(ini5, fin5, mapaResultado, mapaCotas);
            hayPlan5 = !plan_mov5.empty();
            if (hayPlan5) VisualizaPlan(ini5.site, plan_mov5);
            mapaResultado[del.f][del.c] = terreno_original;
          }
          return IDLE;
        }
        contador_bloqueo = 0;
        plan_mov5.pop_front();
        if (sensores.superficie[0] == 'D') tiene_zapatillas = true;
        return a;
      }
      return IDLE;
    }

    // UNA VEZ YA EN LA CASILLA DEL TRAMO---------------------------------------------------------------------
    hayPlan5 = false;
    plan_mov5.clear();
    if (sensores.superficie[0] == 'D') tiene_zapatillas = true;

    if (op == 1)  { nivel5 = Estructura5::INVOCAR_TECNICO; return RAISE; }
    if (op == -1) { nivel5 = Estructura5::INVOCAR_TECNICO; return DIG;   }

    // op == 0, no hace falta ajuste
    nivel5 = Estructura5::INVOCAR_TECNICO;
  }

  // 3. INVOCAR TECNICO -------------------------------------------------------------------------------------------
  if (nivel5 == Estructura5::INVOCAR_TECNICO) {
    // Guardar dónde va el técnico (casilla actual = tf, tc) ANTES de avanzar el iterador
    ultimo_tramo_f = tf;
    ultimo_tramo_c = tc;

    ++it_tramo;
    tramo_actual++;
    plan_mov5.clear();
    hayPlan5 = false;

    if (it_tramo == plan_tuberias.end()) {
      nivel5 = Estructura5::ESPERAR_TECNICO;
    } else {
      nivel5 = Estructura5::MOVER_A_TRAMO;
    }
    return COME;
  }

  // 4. MOVER AL SIGUIENTE TRAMO MIENTRAS EL TECNICO VIENE ----------------------------------------------------------
  if (nivel5 == Estructura5::MOVER_A_TRAMO) {
    if (sensores.superficie[0] == 'D') tiene_zapatillas = true;

    int ntf = it_tramo->fil;
    int ntc = it_tramo->col;
    int nop = it_tramo->op;

    // Navegar al siguiente tramo
    if (sensores.posF != ntf || sensores.posC != ntc) {
      if (!hayPlan5 || plan_mov5.empty()) {
        EstadoI ini5, fin5;
        ini5.site.f = sensores.posF;
        ini5.site.c = sensores.posC;
        ini5.site.brujula = sensores.rumbo;
        ini5.zapatillas = tiene_zapatillas;
        fin5.site.f = ntf;
        fin5.site.c = ntc;
        fin5.site.brujula = norte;
        fin5.zapatillas = tiene_zapatillas;
        plan_mov5 = B_Anchura(ini5, fin5, mapaResultado, mapaCotas);
        hayPlan5 = !plan_mov5.empty();
        if (hayPlan5) VisualizaPlan(ini5.site, plan_mov5);
      }
      if (hayPlan5 && !plan_mov5.empty()) {
        Action a = plan_mov5.front();
        if ((a == WALK || a == JUMP) &&
          (sensores.agentes[2] != '_' || sensores.agentes[6] != '_')) {
          contador_bloqueo++;
          if (contador_bloqueo > 10) {
            contador_bloqueo = 0;
            ubicacion del = Delante({sensores.posF, sensores.posC, sensores.rumbo});
            unsigned char terreno_original = mapaResultado[del.f][del.c];
            mapaResultado[del.f][del.c] = 'P';
            EstadoI ini5, fin5;
            ini5.site.f = sensores.posF;
            ini5.site.c = sensores.posC;
            ini5.site.brujula = sensores.rumbo;
            ini5.zapatillas = tiene_zapatillas;
            fin5.site.f = ntf;
            fin5.site.c = ntc;
            fin5.site.brujula = norte;
            fin5.zapatillas = tiene_zapatillas;
            plan_mov5 = B_Anchura(ini5, fin5, mapaResultado, mapaCotas);
            hayPlan5 = !plan_mov5.empty();
            if (hayPlan5) VisualizaPlan(ini5.site, plan_mov5);
            mapaResultado[del.f][del.c] = terreno_original;
          }
          return IDLE;
        }
        contador_bloqueo = 0;
        plan_mov5.pop_front();
        return a;
      }
      return IDLE;
    }

    // Ya en la casilla del siguiente tramo: modificar terreno si hace falta
    hayPlan5 = false;
    plan_mov5.clear();

    if (nop == 1)  { nivel5 = Estructura5::ESPERAR_TECNICO; return RAISE; }
    if (nop == -1) { nivel5 = Estructura5::ESPERAR_TECNICO; return DIG;   }

    // nop == 0, sin ajuste
    nivel5 = Estructura5::ESPERAR_TECNICO;
  }

  // 5. ESPERAR TECNICO Y ORIENTARSE -------------------------------------------------------------------------------------
  if (nivel5 == Estructura5::ESPERAR_TECNICO) {
    if (sensores.superficie[0] == 'D') tiene_zapatillas = true;

    // Orientarse hacia donde está el técnico (tramo_tecnico_F/C)
    int giros = GirarHaciaI(sensores.posF, sensores.posC, ultimo_tramo_f, ultimo_tramo_c, sensores.rumbo);
    if (giros > 0) return TURN_SR;
    if (giros < 0) return TURN_SL;

    // Ya orientado: esperar a que el técnico llegue y nos mire
    if (sensores.enfrente) {
      nivel5 = Estructura5::INSTALL;
      return INSTALL;
    }

    return COME;
  }

  // 6. INSTALL --------------------------------------------------------------------------------------------------------
  if (nivel5 == Estructura5::INSTALL) {
    if (sensores.superficie[0] == 'D') tiene_zapatillas = true;

    plan_mov5.clear();
    hayPlan5 = false;

    if (it_tramo == plan_tuberias.end()) {
      nivel5 = Estructura5::FIN;
      return IDLE;
    }

    // Hay más tramos: invocar al técnico en la casilla actual (siguiente del plan)
    nivel5 = Estructura5::INVOCAR_TECNICO;
  }

  return IDLE;
}



// =========================================================================
// NIVEL 6
// =========================================================================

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
