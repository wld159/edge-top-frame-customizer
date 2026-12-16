# Edge Top Frame Customizer

These instructions apply only to this repository and its subdirectories.

## Language

- Write Git commit subjects and bodies in English. Summarize the changes in bullet points in the body.
- Write the README, new documentation, and release notes in English. Preserve existing Korean localization and historical Korean test and investigation records.

## Direct pushes and GitHub releases

- This exception applies only to the user-owned repository `https://github.com/wld159/edge-top-frame-customizer.git`. It overrides the fork requirement in the global `AGENTS.md` and `workflows/git-publication.md` for this repository.
- When the user requests a push, push directly to `origin` without asking again for a fork exception. Verify the push URL, destination branch and commit first. Confirm the remote commit after pushing.
- A commit request alone never authorizes a push or release. Publish only the operations the user requests.
- When the user requests a release, publish it on the original GitHub repository. Use `master` as the default release branch. Verify the target commit, create an annotated `vMAJOR.MINOR.PATCH` tag and title the release `vMAJOR.MINOR.PATCH Release`. Publish it as the latest stable release unless the user specifies otherwise.
- Attach `edge-top-frame-customizer.wh.cpp`, `edge-top-frame-customizer-MAJOR.MINOR.PATCH.zip` and `SHA256SUMS.txt`. Exclude local test sources and temporary build artifacts. Verify the published tag, release and checksums of the downloaded assets.
- Force pushes, published history rewrites and deletion of remote branches or tags require separate explicit authorization.
