((nil . ((eval . (setq-local compile-command
                             (format "cmake --build %s -j"
                                     (expand-file-name "build"
                                                       (locate-dominating-file default-directory ".dir-locals.el"))))))))
