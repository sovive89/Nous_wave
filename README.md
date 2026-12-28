# NØuS WAVE

Inteligência acústica e estrutural para condomínios. Módulo único do ecossistema NØuS.

## Escopo
Editor de plantas 2D/3D; tipologias privativas e coletivas; materiais; composição de pavimentos; topologia acústica; sensores; simulação; calibração; testes; monitoramento e diagnóstico.

## Estrutura planejada
- `apps/web`: React/TypeScript, Konva e Three.js.
- `services/api`: Python/FastAPI e persistência PostgreSQL/PostGIS.
- `services/acoustics`: matriz de transferência por frequência, integração IFC e simulação.
- `firmware`: ESP32-C3 e central ESP32-S3, RS-485.
- `docs`: arquitetura e especificações.
- `tests`: testes de integração e validação experimental.

## Estado
Fase de projeto. Nenhum motor acústico ou hardware validado. Não armazenar áudio bruto, credenciais ou plantas reais neste repositório público.
