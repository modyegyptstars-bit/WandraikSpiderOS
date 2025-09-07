#!/usr/bin/env bash
# create_release_tag.sh
# Create a release branch, tag it as beta-1, and push to origin.
# Run this locally in the repository after creating/committing the release/beta-1 branch.

set -euo pipefail

BRANCH="release/beta-1"
TAG="v0.1.0-beta1"
REMOTE=${1:-origin}
BASE=${2:-main}

echo "Creating branch ${BRANCH} from ${BASE}..."
git checkout -b "${BRANCH}" "refs/heads/${BASE}"

echo "Adding release artifacts (ensure you added docs/RELEASE_BETA1.md etc.)"
git add docs/RELEASE_BETA1.md docs/INSTALL_BETA1.md CHANGELOG.md scripts/create_release_tag.sh || true
git commit -m "chore(release): prepare Beta 1 release" || true

echo "Pushing branch to ${REMOTE}..."
git push -u "${REMOTE}" "${BRANCH}"

echo "Creating annotated tag ${TAG}..."
git tag -a "${TAG}" -m "WandraikSpiderOS Deluxe Beta 1"

echo "Pushing tag to ${REMOTE}..."
git push "${REMOTE}" "${TAG}"

echo "Done. Open a PR from ${BRANCH} -> ${BASE} with the PR template release/PR_DESCRIPTION.md"