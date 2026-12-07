#pragma once

#include "veins/modules/application/ieee80211p/DemoBaseApplLayer.h"
#include "veins/modules/application/traci/TraCIDemo11pMessage_m.h"
#include <vector>
#include <mutex>
#include <iostream>
#include <time.h>

const int JANELA_TEMPO = 15;//Mesmo que no TraCIDemoRSU11p.cc

namespace veins {

/*
    Small RSU Demo using 11p
*/

class VEINS_API TraCIDemoRSU11p : public DemoBaseApplLayer {
protected:
    enum DemoApplMessageKinds {
        SEND_MSG_GESTAO,
        SEND_BEACON
    };

    int countFileSynchronization = 0;
    FILE *cfPtrArquivoBeacons = NULL;
    double periodoGestaoBeacon;
    cMessage *eventoEnviaBInf0rmacoeGestao;
    cMessage *eventoEnviaBeacon;
    simtime_t tempoInicioMsgGestaoBeacon;
    std::mutex mtx;
    std::vector<int> listaBeaconsRecebidos;
    std::vector<int> listaAux;

    // ---> AQUI ESTÁ A LISTA NOVA <---
    std::vector<int> historicoVeiculosGeral;

    // --- VARIÁVEIS NOVAS PARA A FILA TEMPORIZADA ---
    cMessage* selfTimerMsg = nullptr;
    int acumuladorVeiculosUnicos = 0;
    simtime_t intervaloEnvio = JANELA_TEMPO;//tempo da lista

    // Declaração das variáveis
    struct tm* data_hora_atual; // Para armazenar data e hora atual
    int qtdCar;
    int qtdCarTransport;
    int qtdCarUtility;
    int qtdCarMotorcycle;

    // Declaração do método gravaDadosJSON
    void gravaDadosJSON();

    // Métodos
    void onWSM(BaseFrame1609_4* wsm) override;
    void onWSA(DemoServiceAdvertisment* wsa) override;
    void recebeBeacon(TraCIDemo11pMessage* pMsg);
    bool existeVeiculoNaListaDeBeacons(int pIdVeiculo);
    void enviaDadosParaGestao();

    // --- MÉTODO NOVO PARA GERENCIAR O DISPARO DO LOTE ---
    void enviarLoteParaAPI();
    void initialize(int stage) override;
    void handleSelfMsg(cMessage* msg) override;
};

}
