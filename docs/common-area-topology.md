# Topologia acústica do pavimento

Complementa ADR-001: interface exclusivamente 2D, planta baixa e elevações por parede. Pavimento completo é a unidade de composição; tipologias privativas e coletivas reutilizáveis.

## Elementos
Corredores, halls, elevadores e poços, escadas, portas corta-fogo, áreas externas, varandas, aberturas, pilares, vigas, forros, pisos, paredes e obstáculos. Classificar limites como abertos, fechados ou variáveis. Portas e elevadores têm estado configurável; elevador pode ser fonte de ruído e vibração.

## Relações e medidas automáticas
Distâncias entre centros de portas, menor distância entre aberturas, distância entre portas opostas, portas e sensores, sensores opostos, sensores e elevadores, distância a paredes e teto. Registrar orientação, alinhamento, visibilidade geométrica, largura de corredor, mudanças de direção, altura e desníveis. Distinguir distância direta de caminho acústico. Detectar oposição por orientação das faces e projeção geométrica; permitir revisão manual.

## Cenários
Portas abertas/fechadas, elevador em operação ou parado, corredores abertos/fechados, áreas externas e fontes de ruído comuns. Materiais e propriedades por superfície. Não presumir estado real sem dados ou instrumentação.

## Editor
Camadas de arquitetura, estrutura, materiais, áreas comuns, dispositivos e cotas. Elevações sincronizadas de cada lado do corredor. Presets de tipologias coletivas, montagem por instâncias, validação de escala e adjacências. Exportar topologia versionada para motor acústico.

## Aceite
Representar apartamentos frente a frente e apartamento frente ao elevador, corredor com extremidade aberta, calcular distâncias e salvar/reabrir configuração. Acurácia acústica depende de calibração experimental.
