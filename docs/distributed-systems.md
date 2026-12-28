# Arquitetura distribuída

Um único produto NØuS WAVE com três sistemas locais e aplicação administrativa.

## firmware/sensor — ESP32-C3
Aquisição de dois microfones e dois piezos; indicadores RGB; processamento de características por frequência; calibração instrumental; autoteste; watchdog; configuração versionada; comunicação RS-485 autenticada; atualização com recuperação conforme capacidade validada. Não transmitir áudio bruto.

## firmware/floor-gateway — ESP32-S3
Descoberta e endereçamento, polling RS-485, sincronização, qualidade do barramento, inventário, agregação temporal, buffer offline, distribuição autenticada de configurações e firmware, diagnóstico por canal. Monitorar alimentação apenas quando instrumentada. Não pressupor capacidade de desligar individualmente sensores sem hardware adequado.

## services/building-controller — central principal
Inventário de pavimentos, sincronização entre gateways, matriz acústica versionada, correlação entre andares, inferência com classe indeterminada, armazenamento local de eventos e telemetria, fila de sincronização com backend, operação offline, diagnóstico agregado, gestão de versões e chaves. Hardware a selecionar por benchmark (Raspberry Pi ou outra plataforma Linux como candidata).

## apps/web e services/api
Administração centralizada de dispositivos, gateways e central principal; projetos, plantas, calibração, laboratório, sonar, diagnósticos, logs, atualizações e auditoria. Motor pesado de simulação separado do processamento online.

## Contratos compartilhados
Identidade hierárquica condomínio/edificação/pavimento/gateway/dispositivo/canal; timestamps, qualidade temporal, versão de firmware e configuração, unidades de medida, flags de validade, eventos de diagnóstico, comandos autenticados com confirmação, contadores antirreplay e compatibilidade de versões.

## Comunicação
Sensor-gateway: RS-485 com protocolo a especificar. Gateway-central: rede IP, MQTT/TLS proposto. Central-backend: conexão autenticada e sincronização resiliente. Meio físico entre pavimentos a definir. Operação degradada explicitamente sinalizada em caso de falha.

## Validação
Testes de bancada por dispositivo, integração de barramento, múltiplos gateways, falha de rede, recuperação, atualização, sincronização, segurança e testes acústicos reais. Arquitetura proposta, ainda não implementada.
