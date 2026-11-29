# Monitoramento remoto com ESP32 e MQTT — projeto acadêmico ODS 3

**Autor:** Julio de Moura Stelzer  
**Disciplina:** Objetos Inteligentes Conectados — Universidade Presbiteriana Mackenzie  
**Apresentação:** [vídeo de demonstração](https://youtu.be/ySOzx8gbeHw)  
**Simulação apresentada:** [projeto no Wokwi](https://wokwi.com/projects/481972156151401473)

## 1. Objetivo e funcionamento

Este trabalho acadêmico explora a comunicação de um sistema de monitoramento remoto associado à ODS 3 — Saúde e Bem-Estar. A proposta de hardware físico emprega um módulo AD8232 e eletrodos para condicionar um sinal cardíaco, ligado a um ESP32. A etapa implementada foi uma **simulação no Wokwi**: um potenciômetro substitui a saída analógica do AD8232, e um LED representa o atuador.

O ESP32 lê a entrada analógica, conecta-se ao Wi-Fi virtual do Wokwi e publica o valor em um tópico MQTT no broker público da HiveMQ. Um cliente MQTT pode acompanhar as leituras e publicar `ON` ou `OFF` em outro tópico. Ao receber um desses comandos, o ESP32 liga ou desliga o LED e publica uma mensagem de confirmação.

O potenciômetro produz um valor ajustável, **não um sinal de ECG**. A implementação física com AD8232 e eletrodos não foi montada nem testada. O trabalho não é dispositivo médico, não realiza diagnóstico e não deve ser usado em pessoas para avaliação de saúde.

## 2. Arquivos do repositório

| Arquivo | Conteúdo |
| --- | --- |
| `sketch.ino` | Código Arduino/C++ executado pelo ESP32. |
| `diagram.json` | Componentes e conexões da simulação no Wokwi. |
| `libraries.txt` | Dependência `PubSubClient` usada para MQTT. |
| `README.md` | Documentação de reprodução, hardware, código, comunicação e testes. |
| `LEIA-ME.md` | Orientações iniciais do projeto; este README contém a documentação atualizada. |

## 3. Materiais e hardware

### 3.1. Simulação executada

| Componente | Quantidade | Função |
| --- | ---: | --- |
| ESP32 DevKit | 1 | Executa o programa, lê a entrada analógica e se conecta por Wi-Fi e MQTT. |
| Potenciômetro virtual | 1 | Gera uma tensão/valor ajustável que substitui a saída do módulo AD8232 para testar o fluxo de dados. |
| LED virtual | 1 | Atuador visual ligado e desligado por comando MQTT. |
| Resistor de 220 Ω | 1 | Limitador de corrente em série com o LED. |

**Conexões previstas em `diagram.json`:**

| Origem | Destino | Função |
| --- | --- | --- |
| Potenciômetro `VCC` | ESP32 `3V3` | Alimentação de 3,3 V. |
| Potenciômetro `GND` | ESP32 `GND` | Referência comum de terra. |
| Potenciômetro `SIG` | ESP32 GPIO 34 (`D34`) | Entrada analógica. |
| ESP32 GPIO 25 (`D25`) | Resistor de 220 Ω → ânodo do LED | Saída digital do atuador. |
| Cátodo do LED | ESP32 `GND` | Retorno do circuito do LED. |

### 3.2. Proposta de montagem física futura

A proposta para evolução compreende ESP32 DevKit, módulo AD8232, cabo e eletrodos de ECG, LED, resistor, protoboard e fios. O AD8232 condicionaria o biopotencial e sua saída analógica substituiria a entrada atualmente representada pelo potenciômetro. Essa montagem e o desempenho do sensor **não foram validados neste trabalho**. Não foram projetadas caixa ou peças impressas em 3D, portanto não há dimensões de peças a informar. Uma eventual montagem em contato com pessoas exigiria projeto e validação de segurança elétrica apropriados.

## 4. Ferramentas e dependências

- [Wokwi](https://wokwi.com/): simulador, editor e compilação do programa para ESP32.
- Ambiente e linguagem Arduino/C++: estrutura do firmware `sketch.ino`.
- Biblioteca `WiFi.h`: conexão do ESP32 à rede simulada `Wokwi-GUEST`.
- Biblioteca `PubSubClient`: conexão, publicação e assinatura MQTT; declarada em `libraries.txt`.
- Broker público `broker.hivemq.com`: intermediação das mensagens MQTT.
- [HiveMQ WebSocket Client](https://www.hivemq.com/demos/websocket-client/): visualização das mensagens e envio de comandos no navegador.

## 5. Como reproduzir no Wokwi

1. Abra a [simulação apresentada](https://wokwi.com/projects/481972156151401473). Caso prefira criar uma cópia manual, crie um projeto ESP32 no Wokwi e copie os conteúdos de `sketch.ino` e `diagram.json`; crie `libraries.txt` com a linha `PubSubClient`.
2. Inicie a simulação e acompanhe o monitor serial. Aguarde as mensagens de conexão Wi-Fi, conexão MQTT e publicações no formato `valor=...; millis=...`.
3. Abra o cliente web da HiveMQ em outra aba. Conecte-se ao broker público e inscreva-se no tópico `mackenzie/julio-ods3-2026/#`.
4. Gire o potenciômetro no Wokwi e observe o valor mudar nas mensagens recebidas no tópico de sensor.
5. No cliente MQTT, publique `ON` no tópico `mackenzie/julio-ods3-2026/comando`: o LED deverá acender. Publique `OFF` no mesmo tópico: ele deverá apagar. O tópico de estado apresenta uma confirmação.

O cliente do navegador usa MQTT sobre WebSocket; o ESP32 usa MQTT sobre TCP na porta 1883. Eles precisam se conectar ao **mesmo broker**. As portas podem ser diferentes por causa do transporte; mantenha no cliente web os valores de conexão oferecidos pela própria página da HiveMQ.

Para evitar colisões com outras pessoas no broker público, altere as variáveis `id` e `base` no início do código para valores próprios. Depois, use a nova base ao assinar tópicos e enviar comandos. Não publique dados pessoais ou de saúde: essa configuração de demonstração é pública, sem autenticação e sem TLS na conexão do ESP32.

## 6. Interfaces e comunicação MQTT

O ESP32 conecta-se à rede virtual `Wokwi-GUEST`, recebe conectividade IP e abre uma conexão TCP com `broker.hivemq.com:1883`. O protocolo MQTT organiza a troca pelo padrão **publicar/assinar**: clientes publicam mensagens em tópicos; o broker as encaminha aos clientes inscritos. A biblioteca `PubSubClient` faz a integração MQTT no firmware.

| Tópico completo | Direção | Conteúdo/exemplo | Finalidade |
| --- | --- | --- | --- |
| `mackenzie/julio-ods3-2026/sensor` | ESP32 → broker → cliente | `valor=2578; millis=79546` | Leitura analógica e tempo do ESP32 desde o início. |
| `mackenzie/julio-ods3-2026/comando` | Cliente → broker → ESP32 | `ON` ou `OFF` | Ligar ou desligar o LED. |
| `mackenzie/julio-ods3-2026/estado` | ESP32 → broker → cliente | `estado=ON; processamento_local_ms=0` | Confirmar o estado aplicado e informar tempo local de processamento. |

O caractere `#` em `mackenzie/julio-ods3-2026/#` permite ao cliente assinar todos os subtópicos dessa base. O campo `millis` é o tempo desde a inicialização do ESP32, não um horário sincronizado. `processamento_local_ms` cobre apenas o trecho de processamento dentro do callback e **não é a latência total** entre cliente e atuador.

## 7. Documentação do código

1. **Configuração e objetos:** `id` identifica o cliente MQTT; `base` define a raiz dos tópicos. `WiFiClient` fornece a conexão de rede e `PubSubClient` implementa a comunicação MQTT.
2. **`setup()`:** inicia o monitor serial, configura o GPIO 25 como saída, monta os nomes dos tópicos, conecta à rede `Wokwi-GUEST` e configura o endereço do broker e a função de recebimento.
3. **`recebe()`:** é chamada quando chega mensagem em um tópico assinado. Converte o conteúdo para texto, aceita apenas `ON` e `OFF` no tópico de comando, altera o LED e publica o estado no tópico de resposta.
4. **`loop()`:** verifica a conectividade Wi-Fi/MQTT, tenta reconectar ao broker quando necessário, mantém o processamento MQTT com `mqtt.loop()` e, aproximadamente a cada segundo, lê `analogRead(34)` e publica o valor.

O programa não gera uma forma de onda ECG e não implementa aquisição a 250 amostras por segundo. Se o Wi-Fi cair após a conexão, o `loop()` aguarda a conexão voltar; o código não implementa uma rotina explícita de reconexão Wi-Fi. É uma limitação a melhorar em versões futuras.

## 8. Testes e resultados observados

Na demonstração, foram observadas a conexão Wi-Fi/MQTT, a mudança da leitura ao mover o potenciômetro e a resposta do LED aos comandos `ON` e `OFF`. Foram feitas quatro medições para cada caminho a partir de contagem manual de quadros em gravações de tela.

| Medição | Leitura simulada: tempo aproximado | Comando do LED | LED: tempo aproximado |
| --- | ---: | --- | ---: |
| 1 | 0,30 s | ON | 0,85 s |
| 2 | 0,67 s | OFF | 3,17 s |
| 3 | 0,80 s | ON | 1,05 s |
| 4 | 1,35 s | OFF | 2,21 s |
| Média | **0,78 s** | — | **1,82 s** |

Para o sensor, foi contado o intervalo entre o término do movimento e a primeira mensagem com o novo valor; o vídeo indicou 45,97 quadros/s. Para o LED, o intervalo foi do clique em Publish à mudança visual; o vídeo indicou 44,85 quadros/s. As médias são estimativas com incerteza de identificação dos eventos e possível variação da taxa de quadros; incluem interface, rede e simulação. O resultado do sensor também inclui a espera pela próxima publicação periódica. Não representam desempenho de um equipamento médico ou de uma montagem física.

## 9. Referências e links

- OASIS. [MQTT Version 5.0](https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html). 2019.
- WOKWI. [ESP32 WiFi Networking](https://docs.wokwi.com/guides/esp32-wifi) e [potenciômetro](https://docs.wokwi.com/parts/wokwi-potentiometer).
- ESPRESSIF SYSTEMS. [ESP32-WROOM-32 datasheet](https://documentation.espressif.com/esp32_wroom-32_datasheet_en.pdf).
- ANALOG DEVICES. [AD8232 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/AD8232.pdf).
- [Vídeo de apresentação](https://youtu.be/ySOzx8gbeHw).
