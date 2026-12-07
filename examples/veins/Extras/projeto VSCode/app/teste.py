from flask import Flask, request, jsonify
import traceback

app = Flask(__name__)

total_veiculos_acumulados = 0

@app.route('/api/dados', methods=['POST'])
def receber_dados():
    global total_veiculos_acumulados
    
    try:
        dados = request.get_json(force=True)
        if not dados:
            return jsonify({"erro": "Payload vazio"}), 400

        qtd_car = dados.get('qtdCar')
        latencia_rede = dados.get('latenciaRede')
        
        # 1. Extraindo as novas informações do JSON (com valores padrão caso falhem)
        janela = dados.get('janela', 0)
        cenario = dados.get('cenario', 'nao_informado')

        if qtd_car is None or latencia_rede is None:
            return jsonify({"erro": "Chaves ausentes"}), 400

        qtd_car = int(qtd_car)
        latencia_rede = int(latencia_rede)
        janela = int(janela)
        total_veiculos_acumulados += qtd_car

        # =========================================================
        # AQUI VOCÊ GRAVA NO BANCO (latencia_rede já vem com os 7 ms, 8 ms...)
        # =========================================================

        # 2. Atualizado o output para mostrar dinamicamente o Cenário e a Janela
        print("\n" + "="*55)
        print(f"[LOTE RECEBIDO] -> Simulação: {str(cenario).upper()} | Janela: {janela}s")
        print(f"-> Veiculos na janela      : {qtd_car}")
        print(f"-> Latencia Recebida do C++: {latencia_rede} ms")
        print(f"-> TOTAL ACUMULADO         : {total_veiculos_acumulados} veiculos")
        print("="*55 + "\n")
        
        return jsonify({"status": "sucesso"}), 200

    except Exception as e:
        erro_str = traceback.format_exc()
        print(f"\n[ERRO FATAL NO SERVIDOR]:\n{erro_str}\n")
        return jsonify({"erro_interno": str(e)}), 500

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=True)