# Makefile additions: package-beta target
.PHONY: package-beta

package-beta:
\t@echo "Packaging Beta 1 artifacts into dist/wandraikspideros-beta1.tar.gz"
\tmkdir -p dist
\tgit ls-files | grep -E '^(kernel/|userspace/|arachnid/|playzone/|cifs/|pkgmgr/|docs/|dev/|scripts/|CHANGELOG.md)' > dist/filelist.txt
\tmkdir -p dist/tmp
\twhile read -r f; do mkdir -p dist/tmp/$(dirname "$f"); cp --parents -a "$f" dist/tmp/; done < dist/filelist.txt || true
\t( cd dist/tmp && tar -czf ../wandraikspideros-beta1.tar.gz . )
\trm -rf dist/tmp
\tls -lh dist/wandraikspideros-beta1.tar.gz