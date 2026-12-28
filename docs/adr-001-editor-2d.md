# ADR-001 — Editor exclusivamente 2D

Status: aprovado pelo responsável do projeto. Esta decisão substitui todas as propostas anteriores de visualização 3D, Three.js e CAD 3D.

## Interface
- Planta baixa XY, com geometria, materiais, ambientes, aberturas e sensores.
- Elevação frontal de cada parede do corredor, com eixo horizontal local ao segmento e eixo vertical Z; selecionar lado e segmento, inclusive corredores curvos ou com mudanças de direção.
- Vistas sincronizadas pelo mesmo identificador de elemento. Editar posição horizontal e altura na elevação atualiza a planta e vice-versa.
- Cotas, altura de instalação, pé-direito, altura do pavimento, portas, vigas, pilares e distância ao teto.
- Konva.js para ambas as vistas. Sem renderização 3D.

## Dados
Manter coordenadas métricas XYZ, orientação, altura e vínculo do sensor com parede e face. Elevação usa distância ao longo do segmento e altura acima do piso. Calcular distâncias espaciais entre sensores e adjacências entre pavimentos sem renderizar volumes. Importação IFC pode extrair geometria e atributos sem exibir 3D.

## Limites
A simplificação é da interface, não necessariamente da física: motor acústico pode utilizar geometria espacial internamente quando necessário. Nenhuma implementação funcional concluída por esta decisão.
