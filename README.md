# Arquitetura Distribuída Baseada em Microsserviços e Redes Veiculares (V2I / IEEE 802.11p)

Repositório oficial da Prova de Conceito (PoC) desenvolvida para monitoramento de fluxo veicular em tempo real e apoio à gestão de congestionamentos urbanos em Vitória da Conquista - BA (cruzamento da Av. Brumado com a Av. Integração / BR-116).

## Mapa dos Artefatos do TCC

| Artefato | Descrição | Localização |
| :--- | :--- | :--- |
| **Diagramas UML** | Casos de Uso, Componentes e Classes | [`examples/veins/Extras/UML`](https://github.com/phyonixbr/veins-veins-5.2/tree/master/examples/veins/Extras/UML) |
| **Backend e Docker** | API Python/Flask (`main.py`), `Dockerfile`, `docker-compose.yml` e `comandos.txt` | [`examples/veins/Extras/projeto VSCode`](https://github.com/phyonixbr/veins-veins-5.2/tree/master/examples/veins/Extras/projeto%20VSCode) |
| **Banco de Dados (MySQL)** | Script DDL de criação da tabela `registros_trafego` (`init.sql`) | [`examples/veins/Extras/projeto VSCode/mysql`](https://github.com/phyonixbr/veins-veins-5.2/tree/master/examples/veins/Extras/projeto%20VSCode/mysql) |
| **Painel Analítico (Power BI)** | Projeto `.pbix` (*DirectQuery*) e exportação completa (`Dashboard.pdf`) | [`examples/veins/Extras/Power Bi`](https://github.com/phyonixbr/veins-veins-5.2/tree/master/examples/veins/Extras/Power%20Bi) |
| **Vídeo Demonstrativo** | Execução síncrona (1:1) integrada de ponta a ponta (`Demonstracao_TCC_Final.mp4`) | [`examples/veins/Extras/Video`](https://github.com/phyonixbr/veins-veins-5.2/tree/master/examples/veins/Extras/Video) |
| **Cenário SUMO / OMNeT++** | Malha viária, rotas e parâmetros da co-simulação | [`examples/veins`](https://github.com/phyonixbr/veins-veins-5.2/tree/master/examples/veins) |
| **Código C++ (OBU e RSU)** | Emissão de beacons (1 Hz), deduplicação e envio HTTP (`libcurl`) | [`src/veins/modules/application/traci`](https://github.com/phyonixbr/veins-veins-5.2/tree/master/src/veins/modules/application/traci) |

## Resumo da Arquitetura Validada

1. **Camada Veicular e Borda (`SUMO` + `OMNeT++ 5.6.2` + `Veins 5.2`):** Co-simulação em tempo real estrito (`1:1`), raio de cobertura da RSU de `250 m`, beacons IEEE 802.11p a `1 Hz` e deduplicação em memória com janelas de agregação de `15 s`, `30 s` e `60 s`.
2. **Camada de Nuvem (`Docker` + `Python/Flask` + `MySQL`):** Recepção dos lotes consolidados via HTTP POST (`/api/dados`), cálculo de latência de persistência e gravação relacional.
3. **Camada de Gestão Visual (`Microsoft Power BI`):** Consulta contínua em modo *DirectQuery* para visualização georreferenciada e séries temporais de retenção semafórica.
