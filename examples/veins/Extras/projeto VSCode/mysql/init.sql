-- Criação do banco de dados de testes caso não exista
CREATE DATABASE IF NOT EXISTS teste;
USE teste;

-- Tabela reestruturada para suportar a telemetria agregada de borda e RTT
CREATE TABLE IF NOT EXISTS registros_trafego (
    id INT AUTO_INCREMENT PRIMARY KEY,
    qtd_veiculos_unicos INT NOT NULL,
    tempo_comunicacao_ms INT NOT NULL,
    tempo_gravacao_ms INT NOT NULL,
    janela_tempo INT NOT NULL,
    tipo_trafego VARCHAR(50) NOT NULL,
    data_hora_registro TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
