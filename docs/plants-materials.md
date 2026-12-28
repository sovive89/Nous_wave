# Plantas e materiais — primeira entrega

## Modelo de dados
Condomínio → edificação → pavimento → instância de tipologia. Tipologias privativas e coletivas são versionadas e reutilizáveis. Ambientes e elementos pertencem à geometria da tipologia; instâncias possuem transformação XYZ, rotação e espelhamento. Elementos podem delimitar múltiplos ambientes; adjacências são relações, não duplicações de paredes.

## Geometria
Sistema métrico XYZ, origem explícita, escala validada, altura de pavimento e pé-direito distintos. Elementos: parede, laje, viga, pilar, porta, janela, guarda-corpo, abertura, piso, forro. Paredes multicamadas com espessura por camada; aberturas vinculadas ao elemento hospedeiro. Sensores com posição XYZ, orientação, suporte e canais. Corredores, halls e áreas externas com limites abertos quando aplicável.

## Materiais
ID, nome, categoria, versão, densidade kg/m³, fonte e incerteza. Camadas construtivas com espessura m. Absorção por frequência e condições de montagem; isolamento por frequência e Rw quando medido para o conjunto construtivo; propriedades elásticas e amortecimento quando disponíveis. Não inferir isolamento ou absorção apenas da densidade. Valores desconhecidos nulos, estimados identificados e editáveis. Separar material de composição construtiva (ex.: parede de bloco + reboco).

## Editor
React/TypeScript/Konva propostos; Three.js em etapa posterior. Ferramentas: selecionar, desenhar parede, ambiente, abertura, elemento estrutural, sensor, cotar, zoom/pan, snap, desfazer/refazer, camadas e propriedades. IFC/DXF em etapa de importação; PDF/imagem como referência com escala e vetorização assistida. Validação de polígonos, dimensões, interseções e referências. Salvar rascunho e publicar versão imutável.

## Primeira entrega executável
Editor 2D com paredes, ambientes, aberturas, materiais e sensores; biblioteca de tipologias; exportação/importação JSON versionada; cálculo de distâncias XYZ e adjacências; testes de geometria. Persistência PostgreSQL/PostGIS e API após estabilização do contrato. Sem necessidade de hardware físico.

## Critérios de aceite
Criar dois apartamentos e corredor, reutilizar tipologia espelhada, cadastrar parede multicamada e janela, posicionar sensores em paredes opostas com altura, calcular distâncias, salvar e reabrir sem perda de dados. Não apresentar previsão acústica como validada nesta fase.
