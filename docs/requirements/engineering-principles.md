# Engineering principles

These rules govern Eden Edge Hub. They were approved with the revised repository audit and restated for Task 000. They are requirements on how decisions are made, not features of the controller.

The approved audit is preserved in [../architecture/repository-audit.md](../architecture/repository-audit.md).

## Requirements-driven hardware selection

Functional requirements choose the hardware. Parts already on hand are for learning and first experiments. They do not define the finished controller.

If a part is unsuitable, incompatible, unreliable, or insufficient, an alternative is proposed for approval. A functional requirement is not removed or reduced to suit a part on the bench. A change to a functional requirement needs explicit approval from the project owner.

When a replacement is proposed, selection considers:

- Functional suitability
- Electrical compatibility
- Reliability
- Engineering quality
- Cost
- Maintainability
- Fitness for the vivarium

Existing equipment is assessed before a replacement is proposed. Owning a part does not override the specification. A replacement is not recommended until that assessment is done, unless reliable documentation already shows a conclusive incompatibility.

## Decision ownership

The project owner decides:

- Functional requirements
- Product design
- Significant architecture
- Hardware selection
- Operating behaviour
- Project scope
- Physical acceptance

The coding agent may identify problems, recommend alternatives, and propose improvements. The agent does not, on its own, adopt a significant design decision, remove a requirement, or widen the scope. Recommendations stay labelled as recommendations until the owner approves them.

## Practical engineering and learning

Eden is a functioning controller and a learning platform. The aim is a real piece of equipment, and an understanding of the electronics, firmware, protocols, control strategy, and commissioning that make it work.

Finishing software quickly does not outrank understanding, reliability, or physical verification. Work proceeds in small tasks aligned with the hardware being learned. Large amounts of functionality are not written ahead of that verification.
