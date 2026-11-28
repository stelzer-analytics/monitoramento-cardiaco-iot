# Protótipo IoT de monitoramento cardíaco - simulação

Proposta educacional relacionada à ODS 3. O ESP32 lê um potenciômetro como substituto da saída analógica do AD8232, publica o valor por MQTT e recebe comandos que acionam um LED. O potenciômetro não simula ECG real e os valores não devem ser interpretados clinicamente. Na montagem física proposta, o potenciômetro seria substituído pelo módulo AD8232 e eletrodos, com avaliação de segurança elétrica apropriada.

## Execução

1. Abra https://wokwi.com/ e crie um projeto ESP32. Substitua o conteúdo de `sketch.ino` e `diagram.json` pelos arquivos desta pasta, e crie `libraries.txt` com `PubSubClient`. Salve e inicie a simulação.
2. No monitor serial, confira conexão Wi-Fi e MQTT. Use um cliente MQTT conectado a `broker.hivemq.com` na porta 1883. Inscreva-se em `mackenzie/julio-ods3-2026/#` e publique `ON` ou `OFF` em `mackenzie/julio-ods3-2026/comando`. O LED deve mudar de estado; o tópico `estado` retorna confirmação. Gire o potenciômetro e observe o tópico `sensor`.
3. Altere `id` e `base` no código para identificadores únicos. O broker público usa comunicação sem criptografia nem autenticação: não envie dados reais ou pessoais.

## Hardware e interfaces

ESP32 DevKit, potenciômetro (SIG no GPIO34; 3V3 e GND), LED e resistor 220 ohms (GPIO25 e GND). No projeto físico, usar AD8232, eletrodos e alimentação isolada. Wokwi-GUEST fornece Wi-Fi; MQTT opera sobre TCP/IP, com publicação periódica e assinatura de comandos.

## Medições

Faça quatro medições de sensor e quatro de atuador. Para sensor, registre em vídeo a mudança do potenciômetro e a chegada da mensagem ao cliente; para atuador, registre o envio do comando e a mudança do LED. Calcule a diferença entre quadros pelo tempo do vídeo e informe a resolução e a incerteza; mantenha os relógios coerentes. O campo processamento_local_ms mede apenas o trecho dentro do ESP32 e não é latência fim a fim. Registre resultados observados sem inventar valores.

## Atenção

Arquivos preparados para teste; ainda precisam ser executados no Wokwi e validados. Este protótipo não é equipamento médico e não produz sinal de ECG real. O broker público pode sofrer indisponibilidade.
