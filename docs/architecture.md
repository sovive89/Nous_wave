# Arquitetura v0.1

## Fluxo
Importar/desenhar → validar escala e geometria → cadastrar materiais → salvar tipologia versionada → instanciar pavimentos → posicionar sensores → simular → calibrar → testar → ativar monitoramento.

## Editor
IFC via IfcOpenShell; DXF via ezdxf (proposto); PDF/imagem como referência com escala e vetorização assistida. Canvas Konva; visualização Three.js. Coordenadas métricas XYZ, transformações de instâncias espelhadas e rotacionadas.

## Modelo de domínio
Edificação, pavimento, tipologia privativa/coletiva, instância de tipologia, ambiente, superfície, abertura, elemento estrutural, material, dispositivo, canal, fonte de teste, cenário, matriz de transferência, calibração, sessão de teste, evento e diagnóstico. IDs estáveis, versões imutáveis de modelos publicados e vínculo de cada evento à versão utilizada.

## Topologia acústica
Corredores, halls, escadas, elevadores, áreas abertas; superfícies opostas, pé-direito, obstáculos, aberturas, adjacências horizontais e verticais. Distâncias XYZ calculadas automaticamente; separar distância euclidiana de caminhos acústicos. Materiais com espessura, densidade, absorção e isolamento por frequência, origem dos dados e incerteza.

## Motor
I-Simpa candidato para propagação aérea; ISO 12354 como referência para transmissão direta e lateral; modelo estrutural a validar. Pré-computar resposta por cenário, fonte, frequência e canal; inferência probabilística com classe indeterminada. Não atribuir responsabilidade automaticamente.

## Hardware
ESP32-C3 removível, dois microfones I2S, dois piezos, três LEDs RGB, RS-485 com alimentação distribuída; central ESP32-S3. Pinagem, ADC e condicionamento ainda pendentes de validação. Telemetria de níveis por banda e vibração, sem áudio bruto; sincronização temporal, autenticação, criptografia e contadores antirreplay.

## Calibração e testes
Calibração instrumental separada da calibração do ambiente. Fontes controladas em posições conhecidas; testes de ruído simultâneo, transmissão lateral, pavimentos adjacentes, portas abertas/fechadas, falhas de sensor. Medir matriz de confusão, taxa de indeterminação e falsos positivos. Validar em dados independentes.

## Segurança
Isolamento por condomínio, controle de acesso, auditoria, retenção configurável, TLS, gestão de chaves e proteção de plantas. Nenhum dado real no repositório público.

## Entrega incremental
1. Editor e persistência de tipologias/topologia.
2. Cadastro e telemetria dos dispositivos.
3. Calibração e laboratório.
4. Motor acústico e inferência validados.
5. Monitoramento e integração NØuS.
