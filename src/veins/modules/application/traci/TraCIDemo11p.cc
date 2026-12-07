//
// Veículo Telemetria - PoC TCC
// Compatível com OMNeT++ 5.6.2 / Veins 5.2
//

#include "veins/modules/application/traci/TraCIDemo11p.h"
#include "veins/modules/application/traci/TraCIDemo11pMessage_m.h"

using namespace veins;

Define_Module(veins::TraCIDemo11p);

void TraCIDemo11p::initialize(int stage)
{
    DemoBaseApplLayer::initialize(stage);
    if (stage == 0) {
        idVeiculo = incrementaVeiculo();
        lastDroveAt = simTime(); // Inicializa o cronómetro
    }
}

// Mantemos vazios para evitar o Broadcast Storm (efeito cascata de mensagens)
void TraCIDemo11p::onWSA(DemoServiceAdvertisment* wsa) {}
void TraCIDemo11p::onWSM(BaseFrame1609_4* frame) {}

void TraCIDemo11p::handleSelfMsg(cMessage* msg)
{
    DemoBaseApplLayer::handleSelfMsg(msg);
}

void TraCIDemo11p::handlePositionUpdate(cObject* obj)
{
    DemoBaseApplLayer::handlePositionUpdate(obj);

    // LÓGICA DE TELEMETRIA: A cada 1 segundo de simulação, o carro envia a sua posição
    if (simTime() - lastDroveAt >= 1.0) {
        TraCIDemo11pMessage* wsm = new TraCIDemo11pMessage();
        populateWSM(wsm);

        // Insere o ID único para a RSU poder deduplicar (contar apenas 1 vez)
        wsm->setIdVeiculo(this->idVeiculo);

        sendDown(wsm); // Dispara o sinal via Wi-Fi (CCH)

        lastDroveAt = simTime(); // Reinicia o cronómetro para o próximo segundo
    }
}

int TraCIDemo11p::incrementaVeiculo()
{
    static int contVeiculo = 0;
    contVeiculo++;
    return contVeiculo;
}
