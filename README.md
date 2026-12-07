Arquitetura Distribuída para Gestão de Trânsito Urbano em Redes Veiculares (V2I)

Repositório oficial do código-fonte, cenários de simulação, microsserviços conteinerizados e painel analítico desenvolvidos para o Trabalho de Conclusão de Curso (TCC) sobre monitoramento inteligente de tráfego urbano no cruzamento da Avenida Brumado com a Avenida Integração (BR-116), em Vitória da Conquista – BA.

🏗️ Visão Geral da Arquitetura

O projeto implementa uma Prova de Conceito (PoC) híbrida ponta a ponta composta por três camadas desacopladas:

Camada de Simulação Veicular (Edge / V2I): Co-simulação em tempo real utilizando SUMO (mobilidade urbana) e OMNeT++ / Veins 5.2 (comunicação sem fio IEEE 802.11p / DSRC). As unidades embarcadas (OBUs) transmitem beacons a 1 Hz e a unidade semafórica (RSU) realiza a filtragem, deduplicação em memória e agregação em lotes temporizados (15 s, 30 s e 60 s).

Camada de Processamento e Persistência (Backend / Docker): Microsserviço REST desenvolvido em Python e orquestrado via Docker Compose, responsável por receber os lotes JSON da RSU e persistir as métricas de fluxo e latência em um banco de dados relacional MySQL.

Camada de Visualização Gerencial (Analytics): Painel interativo construído no Microsoft Power BI conectado diretamente ao MySQL via DirectQuery, oferecendo navegação georreferenciada e filtragem temporal para apoio à decisão operacional.

📂 Estrutura de Diretórios do Projeto

Os arquivos originais do framework Veins 5.2 foram mantidos na raiz, com os módulos desenvolvidos e adaptados para este trabalho organizados nos seguintes caminhos:

src/veins/modules/application/traci/

TraCIDemo11p.cc / .h: Lógica da OBU veicular para emissão periódica de beacons contendo o identificador único do automóvel.

TraCIDemoRSU11p.cc / .h: Lógica da RSU semafórica contendo a constante global JANELA_TEMPO_SEGUNDOS, deduplicação de veículos únicos, aferição de Round-Trip Time (RTT) e envio HTTP POST via cURL.

examples/veins/

App_Conquista2.ini: Arquivo de configuração dos experimentos no OMNeT++ (cenários de tráfego leve, pesado e congestionado).

downtown.net.xml, downtown.rou.xml, downtown.sumocfg, downtown.config.xml: Malha viária georreferenciada, fluxos de tráfego e parametrização do simulador SUMO.

examples/veins/Extras/projeto VSCode/

docker-compose.yml: Orquestração dos contêineres da API Python e do banco MySQL.

app/main.py, app/Dockerfile, app/requirements.txt: Código-fonte do microsserviço de ingestão de dados.

mysql/init.sql: Script DDL para criação automática do banco de dados e da tabela registros_trafego.

comandos.txt: Guia rápido de comandos Docker utilizados na execução.

examples/veins/Extras/Power Bi/

Conquista_2.pbix: Projeto editável do painel analítico no Power BI Desktop (mapa interativo, marcador semafórico e filtros temporais).

Conquista_2.pdf: Exportação estática do painel para visualização rápida diretamente pelo navegador.

🚀 Como Executar o Ambiente

1. Subir o Backend e o Banco de Dados (Docker)

No diretório examples/veins/Extras/projeto VSCode/, execute:

docker compose up -d --build


O banco MySQL executará automaticamente o script mysql/init.sql, preparando a tabela registros_trafego, enquanto a API ficará disponível na porta 5000 (/api/dados).

2. Executar a Co-Simulação (OMNeT++ / Veins / SUMO)

Inicie o daemon do SUMO (sumo-launchd.py) na porta padrão 9999.

Ajuste, se desejar, a constante JANELA_TEMPO_SEGUNDOS (15, 30 ou 60) e o parâmetro tipoTrafego no arquivo src/veins/modules/application/traci/TraCIDemoRSU11p.cc e recompile o projeto no OMNeT++.

Execute a simulação a partir de examples/veins/App_Conquista2.ini selecionando o cenário desejado.

3. Visualizar o Painel (Power BI)

Abra o arquivo examples/veins/Extras/Power Bi/Conquista_2.pbix no Power BI Desktop e atualize as credenciais da fonte de dados MySQL para visualizar os registros em tempo real via DirectQuery.
