# Especificação funcional — NØuS WAVE

Todas as ferramentas pertencem ao mesmo módulo NØuS WAVE.

## 1. Firmware e gateway
ESP32-C3: aquisição I2S de dois microfones, aquisição condicionada de dois piezos, níveis por bandas, indicadores RGB, watchdog, autoteste, configuração persistente, atualização autenticada com recuperação, identificação única, sincronização e RS-485. ESP32-S3: descoberta, endereçamento, coleta, sincronização, buffer offline e transporte autenticado. Validar pinagem, ADC, alimentação e capacidade de memória antes de implementar drivers definitivos.

## 2. Projetos e plantas
CRUD de condomínios, edifícios, pavimentos e versões de projeto; canvas 2D, visualização 3D; IFC/DXF e referências PDF/imagem; escala, cotas, materiais, elementos estruturais, tipologias reutilizáveis, espelhamento, corredores, áreas comuns, adjacências e distâncias XYZ. Presets versionados de materiais, sensores e calibração.

## 3. Comissionamento e calibração
Descoberta de dispositivos, associação à planta, verificação de orientação e acoplamento, calibração instrumental com referência adequada, calibração ambiental por fonte conhecida, comparação antes/depois, histórico, validade e aprovação. Não confundir níveis relativos com dB SPL calibrado.

## 4. Laboratório
Testes de canal, comunicação, sincronização, alimentação quando instrumentada, fontes controladas, múltiplas fontes, transmissão entre andares, simulação de falhas, replay de telemetria sintética, regressão, relatórios e critérios de aceitação configuráveis.

## 5. Visualização sonar
Planta com sensores, mapa de intensidade estimada, candidatos de origem, confiança, bandas de frequência, timeline, filtros por pavimento, sobreposição de matriz simulada e medições. Distinguir medição de inferência; não representar o sistema como sonar ativo nem afirmar localização exata sem validação.

## 6. Diagnóstico e troubleshooting
Cada ocorrência: código estável, severidade, dispositivo/canal, evidência, horário, impacto, causas possíveis, procedimento de verificação, ação sugerida, estado, resolução e histórico. Separar erro confirmado, suspeita e indisponibilidade de medição. Não executar ações destrutivas automaticamente.

| Código | Condição | Verificação |
|---|---|---|
| NET-001 | Dispositivo sem resposta | Alimentação, cabo, endereço, terminação |
| NET-002 | CRC inválido/retransmissões | Ruído no barramento, terminação, cabeamento |
| NET-003 | Endereço duplicado suspeito | Inventário e descoberta |
| MIC-001 | Canal sem sinal ou saturado | Conector, I2S, teste acústico |
| MIC-002 | Desbalanceamento suspeito | Referência acústica e calibração |
| PZ-001 | Resposta de vibração anômala | Acoplamento, cabo, condicionamento |
| PWR-001 | Subtensão, se mensurável | Fonte, queda de tensão |
| SYS-001 | Reinicializações/watchdog | Logs, alimentação, firmware |
| SYS-002 | Firmware incompatível | Matriz de versões |
| CLK-001 | Desvio de sincronização | Relógio e gateway |
| CAL-001 | Calibração ausente/vencida | Recalibrar |
| CAL-002 | Resíduo de calibração excessivo | Geometria, materiais, fontes |
| GEO-001 | Geometria ou escala inválida | Revisar planta |
| SIM-001 | Simulação falhou ou matriz desatualizada | Revisar versão e entradas |
| INF-001 | Origem indeterminada | Não atribuir unidade |
| SEC-001 | Falha de autenticação/replay | Chaves, contadores, auditoria |
| API-001 | Gateway/backend indisponível | Conectividade, fila e serviço |

## 7. Indicadores
Disponibilidade, latência, perda de pacotes, CRC, retransmissões, uptime, resets, versão, qualidade de sincronização, saturação, piso de ruído, desbalanceamento, validade de calibração, erro residual, confiança, indeterminação, falsos positivos em testes, fila offline, idade da matriz. Temperatura/tensão/corrente apenas quando suportadas por hardware. Limiares configuráveis e validados experimentalmente.

## 8. Entregas
Contratos de telemetria e diagnóstico; firmware de bancada; editor e modelo de projetos; gateway e comissionamento; calibração e laboratório; motor acústico; monitor sonar; diagnóstico e manutenção. Testes automatizados e de bancada em cada etapa. Nenhum item desta especificação implica implementação concluída.
