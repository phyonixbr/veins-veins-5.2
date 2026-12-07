from flask import Flask, request, jsonify
import mysql.connector
import time
import traceback

app = Flask(__name__)

total_veiculos_acumulados = 0

def conectar_bd():
    try:
        connection = mysql.connector.connect(
            host='projeto-mysql',  # Mantém o mapeamento do docker-compose
            user='user',
            password='123',
            database='teste'
        )
        return connection
    except mysql.connector.Error as err:
        print("Erro ao conectar ao banco:", err)
        return None

@app.route('/receber_dados', methods=['POST'])
@app.route('/api/dados', methods=['POST'])
def receber_dados():
    global total_veiculos_acumulados
    
    try:
        dados = request.get_json(force=True)
        if not dados:
            return jsonify({"erro": "Payload vazio"}), 400

        # 1. Extração das métricas, incluindo as novas variáveis da simulação
        qtd_car = dados.get('qtdCar')
        latencia_rede = dados.get('latenciaRede')
        janela = dados.get('janela', 0)
        cenario = dados.get('cenario', 'nao_informado')

        if qtd_car is None or latencia_rede is None:
            return jsonify({"erro": "Chaves ausentes 'qtdCar' ou 'latenciaRede'"}), 400

        qtd_car = int(qtd_car)
        latencia_rede = int(latencia_rede)
        janela = int(janela)
        total_veiculos_acumulados += qtd_car

        # =========================================================
        # ⏱️ CRONOMETRAGEM E GRAVAÇÃO NO MYSQL DOCKER
        # =========================================================
        timestamp_inicio_banco = int(time.time() * 1000)

        connection = conectar_bd()
        if connection:
            cursor = connection.cursor()
            
            tempo_gravacao_provisorio = 0

            # 2. Query atualizada para INCLUIR as novas colunas
            # ATENÇÃO: As colunas 'janela_tempo' e 'tipo_trafego' precisam existir na tabela MySQL
            sql = """
                INSERT INTO registros_trafego 
                (qtd_veiculos_unicos, tempo_comunicacao_ms, tempo_gravacao_ms, janela_tempo, tipo_trafego) 
                VALUES (%s, %s, %s, %s, %s)
            """
            val = (qtd_car, latencia_rede, tempo_gravacao_provisorio, janela, cenario)
            cursor.execute(sql, val)
            id_registro = cursor.lastrowid
            connection.commit()

            # Captura o fim da operação e calcula a latência de gravação
            timestamp_fim_banco = int(time.time() * 1000)
            latencia_banco_ms = timestamp_fim_banco - timestamp_inicio_banco

            # Atualiza o registro definitivo com o tempo de persistência real
            sql_update = "UPDATE registros_trafego SET tempo_gravacao_ms = %s WHERE id = %s"
            cursor.execute(sql_update, (latencia_banco_ms, id_registro))
            connection.commit()

            cursor.close()
            connection.close()
        else:
            return jsonify({'mensagem': 'Erro ao conectar ao banco de dados!'}), 500
        # =========================================================

        print("\n" + "="*55)
        print(f"[LOTE GRAVADO NO BANCO DOCKER] -> Simulação: {str(cenario).upper()} | Janela: {janela}s")
        print(f"-> Veiculos na janela      : {qtd_car}")
        print(f"-> Latencia Recebida do C++: {latencia_rede} ms")
        print(f"-> Latencia do Banco Docker: {latencia_banco_ms} ms")
        print(f"-> TOTAL ACUMULADO         : {total_veiculos_acumulados} veiculos")
        print("="*55 + "\n")
        
        return jsonify({
            "status": "sucesso",
            "total_acumulado": total_veiculos_acumulados
        }), 200

    except Exception as e:
        erro_str = traceback.format_exc()
        print(f"\n[ERRO FATAL NO SERVIDOR DOCKER]:\n{erro_str}\n")
        return jsonify({"erro_interno": str(e)}), 500

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)