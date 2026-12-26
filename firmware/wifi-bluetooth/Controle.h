#pragma once
#include <stdint.h>

enum class Canal : uint8_t { Nenhum, Web, Bluetooth };
enum class Resposta : uint8_t { Aceito, Ocupado, Expirado, Invalido, Ignorado };

// A mesma lógica é exercitada no ESP32 e no teste de terminal.
class Controle {
 public:
  static constexpr uint32_t LIMITE_MS = 500;
  char comando = 'S';
  Canal dono = Canal::Nenhum;

  void parar() {
    comando = 'S';
    dono = Canal::Nenhum;
  }

  bool expirar(uint32_t agora) {
    if (dono == Canal::Nenhum || uint32_t(agora - ultimo) < LIMITE_MS) return false;
    parar();
    return true;
  }

  bool desconectar(Canal origem) {
    if (origem != dono || dono == Canal::Nenhum) return false;
    parar();
    return true;
  }

  Resposta receber(char valor, Canal origem, uint32_t agora, bool renovar = false) {
    expirar(agora);
    // Uma parada sempre prevalece, inclusive se vier do outro controle.
    if (valor == 'S') {
      // Se a página interrompeu o Bluetooth, ignore repetições até S ou silêncio.
      if (origem == Canal::Bluetooth) bloquearBT = false;
      else if (dono == Canal::Bluetooth) {
        bloquearBT = true;
        ultimoBT = agora;
      }
      parar();
      return Resposta::Aceito;
    }
    if (origem == Canal::Bluetooth && (valor == '\r' || valor == '\n')) {
      return Resposta::Ignorado;
    }
    if (valor != 'F' && valor != 'B' && valor != 'L' && valor != 'R') {
      parar();
      return Resposta::Invalido;
    }
    if (origem == Canal::Bluetooth && bloquearBT) {
      if (uint32_t(agora - ultimoBT) < LIMITE_MS) {
        ultimoBT = agora;
        return Resposta::Ocupado;
      }
      bloquearBT = false;
    }
    if (renovar && (dono != origem || valor != comando)) return Resposta::Expirado;
    if (dono != Canal::Nenhum && origem != dono) return Resposta::Ocupado;
    dono = origem;
    comando = valor;
    ultimo = agora;
    return Resposta::Aceito;
  }

 private:
  uint32_t ultimo = 0;
  uint32_t ultimoBT = 0;
  bool bloquearBT = false;
};
