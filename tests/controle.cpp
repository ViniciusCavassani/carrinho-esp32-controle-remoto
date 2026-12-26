#include "../firmware/wifi-bluetooth/Controle.h"
#include <cassert>
#include <cstdio>

int main() {
  Controle c;
  const auto web = Canal::Web, bt = Canal::Bluetooth;
  assert(c.comando == 'S');
  assert(c.receber('F', web, 0) == Resposta::Aceito);
  assert(c.receber('R', bt, 490) == Resposta::Ocupado);
  assert(c.comando == 'F' && !c.expirar(499));
  assert(c.expirar(500) && c.comando == 'S');
  assert(c.receber('R', bt, 510) == Resposta::Aceito);
  assert(!c.desconectar(web));
  assert(c.receber('R', bt, 900) == Resposta::Aceito);
  assert(!c.expirar(1010));
  assert(c.receber('\n', bt, 1350) == Resposta::Ignorado);
  assert(c.expirar(1400));
  c.receber('B', web, 1500);
  assert(c.receber('S', bt, 1501) == Resposta::Aceito && c.comando == 'S');
  c.receber('L', bt, 1600);
  assert(c.receber('F', web, 1610) == Resposta::Ocupado);
  assert(c.desconectar(bt) && c.comando == 'S');
  c.receber('F', web, 2000);
  assert(c.receber('?', web, 2020) == Resposta::Invalido && c.comando == 'S');
  c.receber('B', bt, 2200);
  assert(c.receber('S', web, 2201) == Resposta::Aceito && c.comando == 'S');
  assert(c.receber('B', bt, 2220) == Resposta::Ocupado);
  assert(c.receber('B', bt, 2720) == Resposta::Aceito);
  c.receber('S', bt, 2721);
  assert(c.receber('F', web, 3000, true) == Resposta::Expirado);
  c.receber('F', web, 3100);
  assert(c.receber('F', web, 3200, true) == Resposta::Aceito);
  c.receber('S', bt, 3201);
  assert(c.receber('F', web, 3300, true) == Resposta::Expirado);
  assert(c.comando == 'S');
  c.receber('F', web, UINT32_MAX - 200);
  assert(!c.expirar(298) && c.expirar(299));
  assert(c.receber('R', web, 320) == Resposta::Aceito);
  assert(c.receber('L', bt, 820) == Resposta::Aceito && c.comando == 'L');
  puts("Controle OK");
}
