#include "veins/modules/application/traci/TraCIDemoRSU11p.h"
#include "veins/modules/application/traci/TraCIDemo11pMessage_m.h"
#include <iostream>
#include <chrono>
#include <string>

using namespace veins;

Define_Module(veins::TraCIDemoRSU11p);

// ====================================================================
// VARIÁVEL GLOBAL DE TEMPO (Altere apenas aqui: 15, 30 ou 60)
const int JANELA_TEMPO_SEGUNDOS = 15;
const std::string tipoTrafego = "leve"; //Ex: "leve", "pesado", "congestionado, de acordo o mapa escolhido"
// ====================================================================

void TraCIDemoRSU11p::initialize(int stage)
{
    DemoBaseApplLayer::initialize(stage);

    if (stage == 0) {
        acumuladorVeiculosUnicos = 0;
        listaBeaconsRecebidos.clear();

        // 1. Inicializa o ponteiro e agenda o primeiro alarme de acordo o tempo especificado
        selfTimerMsg = new cMessage("enviarLoteTimer");
        scheduleAt(simTime() + JANELA_TEMPO_SEGUNDOS, selfTimerMsg);//tempo da lista Ex: 15, 30, 60
    }
}

void TraCIDemoRSU11p::handleSelfMsg(cMessage* msg)
{
    // 2. Intercepta o alarme, descarrega o lote e reagenda o timer
    if (msg == selfTimerMsg) {
        enviarLoteParaAPI();
        scheduleAt(simTime() + JANELA_TEMPO_SEGUNDOS, selfTimerMsg);//tempo da lista Ex: 15, 30, 60
    }
    else {
        DemoBaseApplLayer::handleSelfMsg(msg);
    }
}

void TraCIDemoRSU11p::onWSA(DemoServiceAdvertisment* wsa)
{
    if (wsa->getPsid() == 42) {
        mac->changeServiceChannel(static_cast<Channel>(wsa->getTargetChannel()));
    }
}

void TraCIDemoRSU11p::onWSM(BaseFrame1609_4* frame)
{
    TraCIDemo11pMessage* wsm = check_and_cast<TraCIDemo11pMessage*>(frame);
    recebeBeacon(wsm);
}

void TraCIDemoRSU11p::recebeBeacon(TraCIDemo11pMessage* pMsg)
{
    if (pMsg == nullptr) return;

    // CORREÇÃO CRUCIAL: Captura o ID real injetado pelo veículo (evita o ID -1)
    int idVehiculoRemetente = pMsg->getIdVeiculo();

    // FILTRO DE DEDUPLICAÇÃO: Verifica se o veículo já foi mapeado
    if (!existeVeiculoNaListaDeBeacons(idVehiculoRemetente)) {
        listaBeaconsRecebidos.push_back(idVehiculoRemetente);
        acumuladorVeiculosUnicos++;
        std::cout << "[FILA RSU] Veiculo unico adicionado ao lote: ID " << idVehiculoRemetente << std::endl;
    }
}

void TraCIDemoRSU11p::enviarLoteParaAPI()
{
    static long long ultimoRTT = 0;

    if (acumuladorVeiculosUnicos > 0) {

        std::cout << "\n[⏰ DISPARO DA FILA] Enviando lote de " << acumuladorVeiculosUnicos
                  << " veiculos para a API!" << std::endl;

        // Monta o payload JSON incluindo a Janela e o Cenário
        std::string jsonPayload = "{\"qtdCar\": " + std::to_string(acumuladorVeiculosUnicos) +
                                  ", \"latenciaRede\": " + std::to_string(ultimoRTT) +
                                  ", \"janela\": " + std::to_string(JANELA_TEMPO_SEGUNDOS) +
                                  ", \"cenario\": \"" + tipoTrafego + "\"}";

        std::string comando = "curl -s -X POST http://192.168.1.100:5000/api/dados "
                              "-H \"Content-Type: application/json\" "
                              "-d '" + jsonPayload + "' > /dev/null";

        auto t0 = std::chrono::high_resolution_clock::now();
        int resultadoCurl = system(comando.c_str());
        (void)resultadoCurl;
        auto t1 = std::chrono::high_resolution_clock::now();

        ultimoRTT = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();

        listaBeaconsRecebidos.clear();
        acumuladorVeiculosUnicos = 0;
    }
}

bool TraCIDemoRSU11p::existeVeiculoNaListaDeBeacons(int pIdVeiculo)
{
    for (size_t i = 0; i < listaBeaconsRecebidos.size(); i++) {
        if (listaBeaconsRecebidos[i] == pIdVeiculo) {
            return true;
        }
    }
    return false;
}
