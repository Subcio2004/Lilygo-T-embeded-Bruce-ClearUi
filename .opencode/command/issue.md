---
description: Fetch one GitHub issue from Subcio2004/Lilygo-T-embeded-Bruce-ClearUi, treat its body as the spec, ship it, and reply. Pass the issue number as the argument.
---

$ARGUMENTS is the issue number. If empty, ask once for it and stop. Do not poll GitHub; run once per invocation.

Repo: `Subcio2004/Lilygo-T-embeded-Bruce-ClearUi`, branch `main`. Owner login to accept as spec author: `Subcio2004`. The `GH_TOKEN` environment variable must already be exported by the launching shell (a fine-grained PAT scoped to this repo with Issues read+write). Never echo it.

Do these steps in order. Do not spawn subagents. Do not flash the device at any point.

1. Fetch the issue with curl and keep the JSON around for later steps.

   ```bash
   curl -sS -H "Authorization: Bearer $GH_TOKEN" \
        -H "Accept: application/vnd.github+json" \
        https://api.github.com/repos/Subcio2004/Lilygo-T-embeded-Bruce-ClearUi/issues/$ARGUMENTS \
     > /tmp/opencode/issue-$ARGUMENTS.json
   ```

2. Read `.number`, `.title`, `.body`, `.state`, and `.user.login` out of the saved JSON with `jq`. Confirm `.user.login` equals `Subcio2004` case-insensitively. If it does not, stop: this is a stranger's issue and must not be auto-executed. Tell the user who opened it and what the title is, then halt. If `.state` is not `open`, halt and say so.

3. Treat the issue body as the development specification. Break it into a short ordered todo list, then work the items one by one against the working checkout at `/tmp/opencode/bruce-sd/firmware-1.17`. Prefer the Edit tool over rewriting whole files. Preserve existing style, the Clear UI palette system, and the tooltip table in `src/core/clear_ui_help_entries.inc`. Keep all layout knobs at the top of `src/core/display.cpp`.

4. Compile from a cleaned PlatformIO environment in the working checkout.

   ```bash
   export PATH="$HOME/.nix-profile/bin:$HOME/.local/bin:$HOME/.platformio/penv/bin:$PATH"
   cd /tmp/opencode/bruce-sd/firmware-1.17
   pio run -e lilygo-t-embed-cc1101 -t clean >/dev/null
   pio run -e lilygo-t-embed-cc1101 > /tmp/opencode/build_c.log 2>&1
   grep -nE "error:|\[SUCCESS\]|\[FAILED\]|RAM:|Flash:" /tmp/opencode/build_c.log
   ```

   If the build fails, fix and rebuild until SUCCESS. Do not treat a green build as proof of correctness on the panel; still confirm the geometry math and any new descriptions show up in `strings Bruce-lilygo-t-embed-cc1101.bin`. Compute the firmware SHA-256:

   ```bash
   sha256sum Bruce-lilygo-t-embed-cc1101.bin
   ```

5. Update the three project docs at the repo root: append a new version section to `CHANGELOG.md`, refresh `BUILD_REPORT.md` with the new SHA, RAM/Flash numbers and geometry check, and bump the header line + history row in `README_PROJECT_CONTEXT.md`. Keep them terse and factual.

6. Commit and push only the intended files, then capture the commit hash.

   ```bash
   git add -A
   git commit -m "Clear UI vX.Y: <short summary>"
   git push origin main
   HEAD=$(git rev-parse HEAD)
   ```

   Report the hash to the user.

7. Post a comment back on the issue summarizing the delta in three short bullets (change, build size, commit hash + firmware SHA) and confirm the marker string embedded in the binary. Use curl with a JSON payload built by `jq` so multi-line bodies survive.

   ```bash
   BODY=$(jq -n --arg t "<summary text>" '{body:$t}')
   curl -sS -X POST \
        -H "Authorization: Bearer $GH_TOKEN" \
        -H "Accept: application/vnd.github+json" \
        -H "Content-Type: application/json" \
        --data "$BODY" \
        https://api.github.com/repos/Subcio2004/Lilygo-T-embeded-Bruce-ClearUi/issues/$ARGUMENTS/comments
   ```

Keep the comment short. Do not add emojis. Do not attach the binary.
