FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

ARG USERNAME=devuser
ARG UID=1000
ARG GID=1000

RUN apt-get update && apt-get install -y --no-install-recommends \
    apt-transport-https \
    ca-certificates \
    curl \
    gnupg \
    git \
    build-essential \
    clang-format \
    && curl -fsSL https://bazel.build/bazel-release.pub.gpg | gpg --dearmor > /usr/share/keyrings/bazel-archive-keyring.gpg \
    && echo "deb [signed-by=/usr/share/keyrings/bazel-archive-keyring.gpg] https://storage.googleapis.com/bazel-apt stable jdk1.8" > /etc/apt/sources.list.d/bazel.list \
    && apt-get update && apt-get install -y --no-install-recommends bazel \
    && rm -rf /var/lib/apt/lists/*

RUN existing_group="$(getent group ${GID} | cut -d: -f1 || true)" \
    && if [ -z "${existing_group}" ]; then \
    groupadd --gid ${GID} ${USERNAME}; \
    elif [ "${existing_group}" != "${USERNAME}" ]; then \
    groupmod --new-name ${USERNAME} ${existing_group}; \
    fi \
    && existing_user="$(getent passwd ${UID} | cut -d: -f1 || true)" \
    && if [ -z "${existing_user}" ]; then \
    useradd --uid ${UID} --gid ${GID} --create-home --shell /bin/bash ${USERNAME}; \
    elif [ "${existing_user}" != "${USERNAME}" ]; then \
    usermod --login ${USERNAME} --home /home/${USERNAME} --move-home --gid ${GID} --shell /bin/bash ${existing_user}; \
    else \
    usermod --home /home/${USERNAME} --move-home --gid ${GID} --shell /bin/bash ${USERNAME}; \
    fi

WORKDIR /workspace
COPY . /workspace

RUN chown -R ${UID}:${GID} /workspace

USER ${USERNAME}

CMD ["bash"]
