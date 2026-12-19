# Updating to a newer Nura

The branches are kept as a small stack of commits on top of Nura's `main`:

```
nura main ── nura-dipper ── nura-dipper-console
```

```sh
git remote add nura https://gitlab.nura.eco/nura/pmaports.git   # once
git fetch nura
git switch nura-dipper          && git rebase nura/main
git switch nura-dipper-console  && git rebase nura-dipper
```

After a rebase:

1. If Nura changed the SDM845 kernel version, check that every patch still applies
   (`pmbootstrap build linux-postmarketos-qcom-sdm845`) and keep the dipper `pkgrel` above Nura's.
2. Build, boot once from RAM (`pmbootstrap flasher boot`), check display, touch, Wi-Fi, USB, then flash.
3. `git push --force-with-lease` the rebased branches.

The base Nura commit of each branch is the commit just before its first `dipper` commit
(`git log --oneline nura/main..nura-dipper`).
