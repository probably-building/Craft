# Getting Involved 

Contributions are welcome, whether they are bug fixes, new features, documentation improvements, or ideas for future direction.

This project is maintained by a solo developer working in spare time, so feature requests and pull requests may be reviewed and integrated gradually. Simpler, focused changes are more likely to be accepted quickly.

The goal is to keep Craft small, predictable, and easy to reason about. Changes that significantly increase complexity should be discussed first.

---
## Getting started

Refer to the [build instructions](Build.md).

---
## Development notes

- Keep behavior consistent and predictable.
- Favor clarity over unnecessary complexity.
- Minimize dependencies and reuse existing functionality.
- Keep systems modular and extensible.
- Preserve existing functionality and compatibility.
- Keep debugging and diagnostic output clear.
- Prefer small, maintainable changes.

---
## Suggested workflow

1. Fork the repository
2. Create a feature branch
3. Make focused changes
4. Test locally
5. Submit a pull request

---
## Bug reports

When reporting issues, include:

- What you tried
- What you expected 
- What actually happened
- Environment details (OS,  version if relevant)

---
## Feature requests

Feature ideas are welcome, especially if they:

- Improve playability
- Strengthen the overall goals of the project
- Can be reasonably implemented

Large or structural changes may need discussion before implementation.

Before submitting a feature request, take a quick look at [the ideas](Roadmap.md). Your idea may already be planned, and this helps keep discussions focused.

---
## Code style

- Prefer readable code over clever code
- Keep functions small and focused
- Avoid over-abstracting early
- Match existing formatting patterns in the project

---
## Documentation Style

Documentation should be written in Markdown (`.md`) for standalone documentation files.

For source code comments, use block comments in the following style:

```rust
/*
 * This is a multi-line
 * comment.
 */
```

Keep comments concise and focused on explaining intent, design decisions, or non-obvious behavior. Avoid comments that simply restate what the code already expresses.

---
## License

By contributing, you agree that your contributions will be licensed under the MIT license.

---
## You might also want to read

- [Overview](README.md) — overview and getting started
- [What's Changed](CHANGELOG.md) — recent changes and history
- [Building Craft](Build.md) — prerequisites and instructions for building
- [Ideas](Roadmap.md) — planned features
- [Legal](Legal.md) — how Craft can be used and shared
